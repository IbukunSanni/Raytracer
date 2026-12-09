-- A Blender scene: its meshes, materials, camera and light, from one .glb.
--     ./build/raytracer assets/scenes/gltf_drone.lua
--     GLTF_DRONE_LIGHT=point ./build/raytracer assets/scenes/gltf_drone.lua
--
-- scripts/export_gltf_drone.py builds the scene, exports it, and renders it in
-- Cycles under the same two lights: a uniform sky, or the file's point light
-- in the dark. The sky is written here because glTF carries none.
--
-- Drone: "Drone" by NateGazzard (https://poly.pizza/m/DNbUoMtG3H),
-- CC BY 3.0; see assets/models/Drone_license.txt.

local path = 'assets/models/gltf_drone.glb'
local light = os.getenv('GLTF_DRONE_LIGHT') or 'sky'

local eye, view, up, fov = gr.gltf_camera(path)

gr.render{
  root = gr.gltf('drone', path),
  output = 'renders/gltf/gltf_drone_' .. light .. '.png',
  width = 640, height = 360,

  eye = eye, view = view, up = up, fov = fov,

  ambient = light == 'sky' and {0.5, 0.7, 1.0} or {0, 0, 0},
  lights = light == 'point' and gr.gltf_lights(path) or {},

  samples = 256,
}
