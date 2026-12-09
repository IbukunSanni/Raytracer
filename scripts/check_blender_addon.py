"""Renders the drone through the Blender add-on and checks what comes back.

    "C:/Program Files/Blender Foundation/Blender 5.0/blender.exe" -b \
        --factory-startup -P scripts/check_blender_addon.py -- OUT_DIR [still|anim]

Run from the repo root after building build/raytracer.

still: F12 on the drone under a uniform sky, kept files on. Writes
OUT_DIR/still.exr and prints the add-on's temporary folder. The pixels Blender
holds must equal the PFM the renderer wrote, which this checks.

anim: a 24-frame turntable at 160 x 90, written as OUT_DIR/anim_####.exr.
Every frame must differ from the one before, and frame 13 must equal a still
rendered at frame 13.

f12 and esc need Blender's window, because only there does F12 run render()
on its own thread. Run them without -b:

    blender.exe --factory-startup -P scripts/check_blender_addon.py -- OUT_DIR f12

f12: F12 as a user presses it; the Render Result must equal the PFM.
esc: a long render, then a real Esc keypress after 3 s (Windows only, and it
takes the keyboard focus). It must stop within a second, and the renderer's
process with it.
"""

import os
import subprocess
import sys
import tempfile
import time

import addon_utils
import bpy
import numpy as np

ROOT = os.getcwd()
SKY = (0.5, 0.7, 1.0)

out_dir, mode = sys.argv[sys.argv.index("--") + 1:][:2]
os.makedirs(out_dir, exist_ok=True)

# Factory settings disable every add-on, so they come first.
bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene

sys.path.insert(0, os.path.join(ROOT, "blender"))
addon_utils.enable("raytracer_engine", default_set=True)
import raytracer_engine  # noqa: E402  (importable only after the path change)

prefs = bpy.context.preferences.addons["raytracer_engine"].preferences
prefs.renderer_path = os.path.join(ROOT, "build", "raytracer.exe")

scene.render.engine = "RAYTRACER"
assert scene.render.engine == "RAYTRACER"
assert "RAYTRACER" in bpy.types.RENDER_PT_format.COMPAT_ENGINES
assert "RAYTRACER" in bpy.types.DATA_PT_lens.COMPAT_ENGINES
print("B1: engine registered, format and lens panels shown")

bpy.ops.import_scene.gltf(
    filepath=os.path.join(ROOT, "assets/models/gltf_drone.glb"))
scene.camera = next(o for o in scene.objects if o.type == "CAMERA")
for light in (o for o in scene.objects if o.type == "LIGHT"):
    light.hide_render = True  # the sky alone, as gltf_drone.lua's 'sky'

scene.world = bpy.data.worlds.new("sky")
scene.world.use_nodes = True
scene.world.node_tree.nodes["Background"].inputs["Color"].default_value = (
    *SKY, 1.0)

scene.render.engine = "RAYTRACER"
scene.render.image_settings.file_format = "OPEN_EXR"
scene.render.image_settings.color_depth = "32"
scene.render.image_settings.exr_codec = "NONE"

if mode == "still":
    scene.render.resolution_x, scene.render.resolution_y = 640, 360
    scene.render.resolution_percentage = 100
    scene.raytracer.samples = 64
    scene.raytracer.keep_files = True
    scene.render.filepath = os.path.join(out_dir, "still.exr")
    bpy.ops.render.render(write_still=True)

    temp = tempfile.gettempdir()
    folder = max((os.path.join(temp, d) for d in os.listdir(temp)
                  if d.startswith("raytracer_")), key=os.path.getmtime)
    image = bpy.data.images.load(scene.render.filepath)
    held = np.empty(640 * 360 * 4, dtype=np.float32)
    image.pixels.foreach_get(held)
    held = held.reshape(360, 640, 4)
    written = raytracer_engine.read_pfm(os.path.join(folder, "frame.pfm"))
    diff = np.abs(held[:, :, :3] - written).max()
    print(f"B2: kept files in {folder}")
    print(f"B2: max |Blender - PFM| = {diff:g}, alpha {held[:, :, 3].min()}")
    print(f"B2: mean linear colour {written.reshape(-1, 3).mean(axis=0)}")
    assert diff == 0.0, "Blender's pixels differ from the renderer's PFM"

elif mode == "anim":
    drone = [o for o in scene.objects if o.type == "MESH" and
             not o.name.lower().startswith("plane")]
    pivot = bpy.data.objects.new("pivot", None)
    scene.collection.objects.link(pivot)
    for part in drone:
        part.parent = pivot
    scene.frame_start, scene.frame_end = 1, 24
    bpy.context.preferences.edit.keyframe_new_interpolation_type = "LINEAR"
    pivot.rotation_euler = (0.0, 0.0, 0.0)
    pivot.keyframe_insert("rotation_euler", frame=1)
    pivot.rotation_euler = (0.0, 0.0, 6.2832 * 23 / 24)
    pivot.keyframe_insert("rotation_euler", frame=24)

    scene.render.resolution_x, scene.render.resolution_y = 160, 90
    scene.raytracer.samples = 16
    scene.render.filepath = os.path.join(out_dir, "anim_####")
    bpy.ops.render.render(animation=True)

    frames = []
    for frame in range(1, 25):
        image = bpy.data.images.load(
            os.path.join(out_dir, f"anim_{frame:04d}.exr"))
        pixels = np.empty(160 * 90 * 4, dtype=np.float32)
        image.pixels.foreach_get(pixels)
        frames.append(pixels)
    same = [i + 2 for i in range(23)
            if np.array_equal(frames[i], frames[i + 1])]
    print(f"B3: {len(frames)} frames; identical to the frame before: {same}")
    assert not same, "the turntable did not move between these frames"

    # A frame from the animation must be the frame it claims to be, not one
    # posed a frame late: a still rendered at frame 13 gives the same pixels.
    scene.frame_set(13)
    scene.render.filepath = os.path.join(out_dir, "still_13.exr")
    bpy.ops.render.render(write_still=True)
    image = bpy.data.images.load(scene.render.filepath)
    still = np.empty(160 * 90 * 4, dtype=np.float32)
    image.pixels.foreach_get(still)
    print(f"B3: frame 13 of the animation equals a still at frame 13: "
          f"{np.array_equal(still, frames[12])}")
    assert np.array_equal(still, frames[12]), "the animation lags its frame"

elif mode in ("f12", "esc"):
    scene.render.resolution_x, scene.render.resolution_y = 640, 360
    scene.raytracer.samples = 64 if mode == "f12" else 4096
    scene.raytracer.keep_files = mode == "f12"
    state = {}

    def press_escape():
        """A real Esc, through Windows, to this Blender's foreground window.

        Simulated events skip the path that turns Esc into Blender's break
        flag, which is what test_break() reads, so they can't test this.
        """
        import ctypes
        user32 = ctypes.windll.user32
        found = []

        @ctypes.WINFUNCTYPE(ctypes.c_bool, ctypes.c_void_p, ctypes.c_void_p)
        def visit(hwnd, _):
            pid = ctypes.c_ulong()
            user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
            if pid.value == os.getpid() and user32.IsWindowVisible(hwnd):
                found.append(hwnd)
            return True

        user32.EnumWindows(visit, 0)
        user32.SetForegroundWindow(found[0])
        user32.keybd_event(0x1B, 0, 0, 0)  # VK_ESCAPE down
        user32.keybd_event(0x1B, 0, 2, 0)  # and up

    def renderer_alive():
        tasks = subprocess.run(
            ["tasklist", "/FI", "IMAGENAME eq raytracer.exe"],
            capture_output=True, text=True).stdout
        return "raytracer.exe" in tasks

    def finish():
        try:
            check()
        finally:
            bpy.ops.wm.quit_blender()

    def check():
        if mode == "esc":
            stopped = time.time() - state["esc"]
            alive = renderer_alive()
            print(f"B3: Esc stopped the render in {stopped:.2f} s; "
                  f"renderer still running: {alive}")
            ok = stopped < 1.0 and not alive
        else:
            path = os.path.join(out_dir, "f12.exr")
            bpy.data.images["Render Result"].save_render(path)
            image = bpy.data.images.load(path)
            held = np.empty(640 * 360 * 4, dtype=np.float32)
            image.pixels.foreach_get(held)
            temp = tempfile.gettempdir()
            folder = max((os.path.join(temp, d) for d in os.listdir(temp)
                          if d.startswith("raytracer_")), key=os.path.getmtime)
            written = raytracer_engine.read_pfm(
                os.path.join(folder, "frame.pfm"))
            diff = np.abs(held.reshape(360, 640, 4)[:, :, :3] - written).max()
            print(f"B2: F12 on the render thread, "
                  f"max |Blender - PFM| = {diff:g}")
            ok = diff == 0.0
        print("RESULT", "PASS" if ok else "FAIL")

    def watch():
        running = bpy.app.is_job_running("RENDER")
        elapsed = time.time() - state["start"]
        if running and mode == "esc" and "esc" not in state and elapsed > 3.0:
            state["esc"] = time.time()
            press_escape()
        if running and elapsed < 120.0:
            return 0.02
        finish()
        return None

    def start():
        window = bpy.context.window_manager.windows[0]
        with bpy.context.temp_override(window=window):
            bpy.ops.render.render("INVOKE_DEFAULT")
        state["start"] = time.time()
        bpy.app.timers.register(watch, first_interval=0.2)
        return None

    bpy.app.timers.register(start, first_interval=2.0)
