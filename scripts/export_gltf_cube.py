"""Exports one cube from Blender twice, as .glb and as a Y-up OBJ.

    blender --background --factory-startup --python scripts/export_gltf_cube.py

Writes assets/models/gltf_cube.glb and assets/models/gltf_cube.obj, relative
to the working directory. The cube is scaled, rotated and moved, under an
empty that is rotated and moved too, so a loader that drops a transform, or
applies the two in the wrong order, puts it somewhere else. Both exporters
bake that hierarchy and convert Blender's Z-up to Y-up, so the two files
hold the same triangles in the same place.
"""

import math
import os

import bpy

OUT_DIR = os.path.join(os.getcwd(), "assets", "models")

bpy.ops.object.select_all(action="SELECT")
bpy.ops.object.delete()

bpy.ops.object.empty_add(location=(0.5, -0.5, 2.5),
                         rotation=(0.0, 0.0, math.radians(30)))
parent = bpy.context.object
parent.name = "Pivot"

bpy.ops.mesh.primitive_cube_add(size=2.0, location=(1.0, 0.5, 0.0),
                                rotation=(math.radians(15), 0.0,
                                          math.radians(25)))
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
