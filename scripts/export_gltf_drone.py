"""Builds a Blender scene around the drone, exports it, and renders it in Cycles.

    blender --background --factory-startup --python scripts/export_gltf_drone.py

Run from the repo root. Writes assets/models/gltf_drone.glb, then two Cycles
references of the same scene, one per kind of light:

    renders/gltf/gltf_drone_sky_cycles.png     a uniform sky, the lamp off
    renders/gltf/gltf_drone_point_cycles.png   the point light, the sky black

assets/scenes/gltf_drone.lua renders the .glb to match. glTF carries no sky, so
SKY is written in both files.

Drone: "Drone" by NateGazzard (https://poly.pizza/m/DNbUoMtG3H), CC BY 3.0;
see assets/models/Drone_license.txt. Its palette image is not in the repo, so
the colours here are made up, one for each kind of part.
"""

import math
import os

import bpy
from mathutils import Vector

ROOT = os.getcwd()
SKY = (0.5, 0.7, 1.0)


def Matte(name, color):
    material = bpy.data.materials.new(name)
    material.use_nodes = True
    shader = material.node_tree.nodes["Principled BSDF"]
    shader.inputs["Base Color"].default_value = (*color, 1.0)
    # No highlight: what is left is Lambertian, which is what the loader makes.
    shader.inputs["Specular IOR Level"].default_value = 0.0
    return material


bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene

body, rotor, floor = (Matte("Body", (0.8, 0.3, 0.1)),
                      Matte("Rotor", (0.1, 0.1, 0.12)),
                      Matte("Floor", (0.6, 0.6, 0.6)))

bpy.ops.wm.obj_import(filepath=os.path.join(ROOT, "assets/models/Drone.obj"),
                      forward_axis="NEGATIVE_Z", up_axis="Y")
for part in list(bpy.context.selected_objects):
    part.data.materials.clear()
    part.data.materials.append(rotor if part.name.startswith("Rotor") else body)
    part.scale = (4.0, 4.0, 4.0)
    part.location = (0.0, 0.0, 1.0)
    # The OBJ's own normals are flat and would override the smoothing below.
    bpy.context.view_layer.objects.active = part
    bpy.ops.mesh.customdata_custom_splitnormals_clear()
# Smooth, except across edges sharper than 30 degrees.
bpy.ops.object.shade_smooth_by_angle(angle=math.radians(30),
                                      keep_sharp_edges=False)

bpy.ops.mesh.primitive_plane_add(size=20.0)
bpy.context.object.data.materials.append(floor)

bpy.ops.object.light_add(type="POINT", location=(2.0, -2.5, 4.0))
lamp = bpy.context.object
lamp.data.energy = 400.0
lamp.data.shadow_soft_size = 0.0  # a point: the renderer has no soft shadows

bpy.ops.object.camera_add(location=(3.2, -3.6, 3.0))
camera = bpy.context.object
camera.rotation_euler = (Vector((0.0, 0.4, 0.8)) -
                         camera.location).to_track_quat("-Z", "Y").to_euler()
scene.camera = camera
scene.render.resolution_x, scene.render.resolution_y = 640, 360

bpy.ops.export_scene.gltf(
    filepath=os.path.join(ROOT, "assets/models/gltf_drone.glb"),
    export_format="GLB", export_yup=True, export_cameras=True,
    export_lights=True, export_import_convert_lighting_mode="COMPAT")

scene.render.engine = "CYCLES"
scene.cycles.device = "CPU"
scene.cycles.samples = 256
scene.cycles.use_adaptive_sampling = False
scene.cycles.use_denoising = False
scene.cycles.pixel_filter_type = "BOX"
scene.cycles.filter_width = 1.0
scene.cycles.max_bounces = scene.cycles.diffuse_bounces = 8
scene.cycles.sample_clamp_indirect = 0.0
scene.view_settings.view_transform = "Standard"  # sRGB and nothing else
scene.render.image_settings.file_format = "PNG"

scene.world = bpy.data.worlds.new("sky")
scene.world.use_nodes = True
background = scene.world.node_tree.nodes["Background"]
background.inputs["Color"].default_value = (*SKY, 1.0)

for name, sky_strength in (("sky", 1.0), ("point", 0.0)):
    background.inputs["Strength"].default_value = sky_strength
    lamp.hide_render = name == "sky"
    scene.render.filepath = os.path.join(
        ROOT, "renders/gltf", f"gltf_drone_{name}_cycles.png")
    bpy.ops.render.render(write_still=True)
