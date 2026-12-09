"""Raytracer as a Blender render engine.

F12 exports the scene to a temporary .glb, runs the renderer on it as a
separate process, and reads the float image it writes back into Blender.
Ctrl+F12 does the same once per frame. Esc stops the renderer.

Install: Edit > Preferences > Add-ons > Install from Disk, pick this folder
zipped, then set the renderer's path in the add-on's preferences.
"""

import os
import queue
import re
import shutil
import subprocess
import tempfile
import threading
import time

import bpy
import numpy as np

bl_info = {
    "name": "Raytracer",
    "author": "Ibukun Sanni",
    "version": (0, 3, 0),
    "blender": (4, 2, 0),
    "location": "Properties > Render > Render Engine",
    "description": "Renders with the Raytracer path tracer",
    "category": "Render",
}

ENGINE_ID = "RAYTRACER"

# The renderer logs "INFO  [render] 40%" at each tenth of the frame.
PROGRESS_LINE = re.compile(r"\[render\]\s+(\d+)%")


class RaytracerPreferences(bpy.types.AddonPreferences):
    bl_idname = __name__

    renderer_path: bpy.props.StringProperty(
        name="Renderer",
        description="The raytracer executable",
        subtype="FILE_PATH",
    )

    def draw(self, context):
        self.layout.prop(self, "renderer_path")


class RaytracerSettings(bpy.types.PropertyGroup):
    samples: bpy.props.IntProperty(
        name="Samples",
        description="Samples per pixel",
        default=64,
        min=1,
        soft_max=4096,
    )
    max_depth: bpy.props.IntProperty(
        name="Max Bounces",
        description="Longest path, in bounces",
        default=8,
        min=1,
        soft_max=64,
    )
    keep_files: bpy.props.BoolProperty(
        name="Keep Files",
        description="Leave the exported .glb, the driver and the image in the "
        "temporary folder, and print where it is",
        default=False,
    )


def world_radiance(scene):
    """The world's uniform colour times its strength, or black.

    glTF carries no environment, so the world reaches the renderer as its
    ambient term. Only a plain colour can travel that way: a texture plugged
    into the Background node is ignored.
    """
    world = scene.world
    if world is None:
        return (0.0, 0.0, 0.0)
    tree = world.node_tree
    if tree is not None:
        for node in tree.nodes:
            if node.type == "BACKGROUND" and not node.mute:
                color = node.inputs["Color"].default_value
                strength = node.inputs["Strength"].default_value
                return tuple(c * strength for c in color[:3])
    return tuple(world.color)


def lua_string(text):
    # A long bracket needs no escaping, so Windows backslashes survive.
    return "[==[" + text + "]==]"


def write_driver(path, glb, pfm, width, height, ambient, max_depth):
    lines = [
        "local path = " + lua_string(glb),
        "local eye, view, up, fov = gr.gltf_camera(path)",
        "gr.render{",
        "  root = gr.gltf('scene', path),",
        "  output = " + lua_string(pfm) + ",",
        f"  width = {width}, height = {height},",
        "  eye = eye, view = view, up = up, fov = fov,",
        "  ambient = {%r, %r, %r}," % ambient,
        "  lights = gr.gltf_lights(path),",
        f"  max_depth = {max_depth},",
        "}",
    ]
    with open(path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def read_pfm(path):
    """The PFM's pixels as (height, width, 3) floats, bottom row first."""
    with open(path, "rb") as f:
        data = f.read()
    tokens = data.split(maxsplit=4)[:4]  # PF, width, height, scale
    if tokens[0] != b"PF":
        raise ValueError(f"{path} is not a colour PFM")
    width, height, scale = int(tokens[1]), int(tokens[2]), float(tokens[3])
    dtype = "<f4" if scale < 0 else ">f4"
    pixels = np.frombuffer(data[-width * height * 12 :], dtype=dtype)
    return pixels.reshape(height, width, 3)


def export_glb(path, frame):
    """Exports the scene as Blender's main thread sees it, at `frame`."""
    scene = bpy.context.scene
    if scene.frame_current != frame:
        scene.frame_set(frame)
    # Without export_current_frame the exporter poses every animated object
    # at frame 0, and each frame of Ctrl+F12 comes out the same.
    # The renderer applies no skins, so rigged meshes must arrive already
    # posed (export_skins=False), and objects parented to bones must be placed
    # by the posed bone, not the rest pose, or they end up inside the mesh.
    bpy.ops.export_scene.gltf(
        filepath=path,
        export_format="GLB",
        export_yup=True,
        export_cameras=True,
        export_lights=True,
        export_import_convert_lighting_mode="COMPAT",
        export_animations=False,
        export_current_frame=True,
        export_apply=True,
        use_renderable=True,
        export_skins=False,
        export_rest_position_armature=False,
    )


# Exports waiting for the main thread: (path, frame, done event, errors).
EXPORTS = queue.Queue()


def run_queued_exports():
    """A timer on the main thread, which is the only place operators work."""
    while not EXPORTS.empty():
        path, frame, done, errors = EXPORTS.get()
        try:
            export_glb(path, frame)
        except Exception as error:  # handed to the render thread to report
            errors.append(error)
        done.set()
    return 0.05


def pump_lines(stream, lines):
    for line in iter(stream.readline, ""):
        lines.put(line)
    stream.close()


class RaytracerEngine(bpy.types.RenderEngine):
    bl_idname = ENGINE_ID
    bl_label = "Raytracer"
    bl_use_preview = False

    def render(self, depsgraph):
        scene = depsgraph.scene
        settings = scene.raytracer
        scale = scene.render.resolution_percentage / 100.0
        width = int(scene.render.resolution_x * scale)
        height = int(scene.render.resolution_y * scale)

        renderer = bpy.context.preferences.addons[__name__].preferences
        renderer = bpy.path.abspath(renderer.renderer_path)
        if not os.path.isfile(renderer):
            self.report(
                {"ERROR"},
                "Raytracer: set the renderer's path in " "the add-on's preferences",
            )
            return
        if scene.camera is None:
            self.report({"ERROR"}, "Raytracer: the scene has no camera")
            return

        folder = tempfile.mkdtemp(prefix="raytracer_")
        glb = os.path.join(folder, "scene.glb")
        driver = os.path.join(folder, "driver.lua")
        pfm = os.path.join(folder, "frame.pfm")

        try:
            self.update_stats("", "Raytracer: exporting")
            if not self.export_on_main_thread(glb, scene.frame_current):
                return
            write_driver(
                driver,
                glb,
                pfm,
                width,
                height,
                world_radiance(scene),
                settings.max_depth,
            )

            if not self.run_renderer(renderer, driver, settings.samples):
                return

            pixels = read_pfm(pfm).reshape(-1, 3)
            rgba = np.empty((pixels.shape[0], 4), dtype=np.float32)
            rgba[:, :3] = pixels
            rgba[:, 3] = 1.0

            result = self.begin_result(0, 0, width, height)
            # Blender's rows run bottom to top too, so the PFM goes in
            # unflipped.
            result.layers[0].passes["Combined"].rect.foreach_set(rgba.ravel())
            self.end_result(result)
        finally:
            if settings.keep_files:
                print(f"Raytracer: files kept in {folder}")
            else:
                shutil.rmtree(folder, ignore_errors=True)

    def export_on_main_thread(self, glb, frame):
        """Exports the scene. False if it failed or the user pressed Esc.

        In Blender's window F12 calls render() on a thread of its own, whose
        context has no active object, so the glTF exporter fails there. The
        export goes to the main thread instead, and this waits for it. With
        -b there is no other thread and no event loop to run the timer, so
        the export happens right here.
        """
        if threading.current_thread() is threading.main_thread():
            export_glb(glb, frame)
            return True
        done, errors = threading.Event(), []
        EXPORTS.put((glb, frame, done, errors))
        while not done.wait(0.05):
            if self.test_break():
                return False
        if errors:
            self.report({"ERROR"}, f"Raytracer: export failed: {errors[0]}")
            return False
        return True

    def run_renderer(self, renderer, driver, samples):
        """Runs the renderer to the end. False if it failed or was stopped."""
        env = dict(os.environ, RT_SPP=str(samples))
        process = subprocess.Popen(
            [renderer, driver],
            env=env,
            text=True,
            cwd=os.path.dirname(driver),
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0),
        )

        # A reader thread, so a quiet renderer never blocks the Esc check.
        lines = queue.Queue()
        threading.Thread(
            target=pump_lines, args=(process.stdout, lines), daemon=True
        ).start()
        log = []
        self.update_stats("", "Raytracer: rendering")
        while True:
            if self.test_break():
                process.kill()
                process.wait()
                return False
            while not lines.empty():
                line = lines.get()
                log.append(line)
                match = PROGRESS_LINE.search(line)
                if match:
                    self.update_progress(int(match.group(1)) / 100.0)
            if process.poll() is not None and lines.empty():
                break
            time.sleep(0.05)

        if process.returncode != 0:
            tail = "".join(log[-5:]).strip()
            self.report(
                {"ERROR"}, f"Raytracer failed ({process.returncode}): " f"{tail}"
            )
            return False
        self.update_progress(1.0)
        return True


class RAYTRACER_PT_sampling(bpy.types.Panel):
    bl_label = "Sampling"
    bl_space_type = "PROPERTIES"
    bl_region_type = "WINDOW"
    bl_context = "render"
    COMPAT_ENGINES = {ENGINE_ID}

    @classmethod
    def poll(cls, context):
        return context.engine in cls.COMPAT_ENGINES

    def draw(self, context):
        settings = context.scene.raytracer
        layout = self.layout
        layout.use_property_split = True
        layout.prop(settings, "samples")
        layout.prop(settings, "max_depth")
        layout.prop(settings, "keep_files")


def builtin_panels():
    """Blender's own panels that work for any engine.

    A custom engine sees only the panels that list it in COMPAT_ENGINES, so
    without this the output size, camera and light panels disappear.
    BLENDER_RENDER marks the panels that aren't tied to Eevee or Cycles.
    """
    for panel in bpy.types.Panel.__subclasses__():
        engines = getattr(panel, "COMPAT_ENGINES", None)
        if engines is not None and "BLENDER_RENDER" in engines:
            yield panel


CLASSES = (
    RaytracerPreferences,
    RaytracerSettings,
    RaytracerEngine,
    RAYTRACER_PT_sampling,
)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)
    bpy.types.Scene.raytracer = bpy.props.PointerProperty(type=RaytracerSettings)
    for panel in builtin_panels():
        panel.COMPAT_ENGINES.add(ENGINE_ID)
    bpy.app.timers.register(run_queued_exports, persistent=True)


def unregister():
    if bpy.app.timers.is_registered(run_queued_exports):
        bpy.app.timers.unregister(run_queued_exports)
    for panel in builtin_panels():
        panel.COMPAT_ENGINES.discard(ENGINE_ID)
    del bpy.types.Scene.raytracer
    for cls in reversed(CLASSES):
        bpy.utils.unregister_class(cls)
