"""Exports one cube from Blender twice, as .glb and as a Y-up OBJ, then again
with a camera.

    blender --background --factory-startup --python scripts/export_gltf_cube.py

Writes assets/models/gltf_cube.glb and assets/models/gltf_cube.obj, relative
to the working directory. The cube is scaled, rotated and moved, under an
empty that is rotated and moved too, so a loader that drops a transform, or
applies the two in the wrong order, puts it somewhere else. Both exporters
bake that hierarchy and convert Blender's Z-up to Y-up, so the two files
hold the same triangles in the same place.

Then a camera is added under the same empty, and the scene is written as
assets/models/gltf_cube_camera.glb and assets/models/gltf_cube_camera.blend,
so Cycles can render the very scene the .glb holds. The camera frames the
cube as gltf_cube.lua does, 40 degrees tall at 480 by 360. Its lens is set
across the width, Blender's own fit for a landscape frame, so the exporter
has to turn it into a vertical yfov.
"""

import math
import os

import bpy
from mathutils import Matrix, Vector

OUT_DIR = os.path.join(os.getcwd(), "assets", "models")
WIDTH, HEIGHT = 480, 360
FOVY_DEGREES = 40.0

bpy.ops.object.select_all(action="SELECT")
bpy.ops.object.delete()

bpy.ops.object.empty_add(
    location=(0.5, -0.5, 2.5), rotation=(0.0, 0.0, math.radians(30))
)
parent = bpy.context.object
parent.name = "Pivot"

bpy.ops.mesh.primitive_cube_add(
    size=2.0,
    location=(1.0, 0.5, 0.0),
    rotation=(math.radians(15), 0.0, math.radians(25)),
)
cube = bpy.context.object
cube.name = "Cube"
cube.scale = (1.0, 1.5, 0.6)
cube.parent = parent

bpy.ops.export_scene.gltf(
    filepath=os.path.join(OUT_DIR, "gltf_cube.glb"),
    export_format="GLB",
    export_yup=True,
    export_materials="NONE",
    export_cameras=False,
    export_lights=False,
)

bpy.ops.wm.obj_export(
    filepath=os.path.join(OUT_DIR, "gltf_cube.obj"),
    up_axis="Y",
    forward_axis="NEGATIVE_Z",
    export_selected_objects=False,
    export_uv=False,
    export_normals=False,
    export_materials=False,
)

# gltf_cube.lua's eye and look-at, which are Y-up, turned into Blender's
# Z-up: glTF (x, y, z) is Blender (x, -z, y).
eye = Vector((7.0, -6.0, 5.0))
target = Vector((1.1, 0.5, 2.3))

bpy.ops.object.camera_add()
camera = bpy.context.object
camera.name = "Camera"
camera.parent = parent
rotation = (target - eye).to_track_quat("-Z", "Y").to_matrix().to_4x4()
camera.matrix_world = Matrix.Translation(eye) @ rotation

scene = bpy.context.scene
scene.camera = camera
scene.render.resolution_x = WIDTH
scene.render.resolution_y = HEIGHT
scene.render.resolution_percentage = 100

# A landscape frame fits the lens across the width, so the angle set here is
# horizontal; this one is 40 degrees tall.
half_height = math.tan(math.radians(FOVY_DEGREES) / 2.0)
camera.data.sensor_fit = "AUTO"
camera.data.angle = 2.0 * math.atan(half_height * WIDTH / HEIGHT)

bpy.ops.export_scene.gltf(
    filepath=os.path.join(OUT_DIR, "gltf_cube_camera.glb"),
    export_format="GLB",
    export_yup=True,
    export_materials="NONE",
    export_cameras=True,
    export_lights=False,
)

bpy.ops.wm.save_as_mainfile(filepath=os.path.join(OUT_DIR, "gltf_cube_camera.blend"))
