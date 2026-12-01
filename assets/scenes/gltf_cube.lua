-- One Blender cube, loaded from .glb or from the OBJ exported beside it.
--     ./build/raytracer assets/scenes/gltf_cube.lua                  -- .glb
--     GLTF_CUBE_SOURCE=obj ./build/raytracer assets/scenes/gltf_cube.lua
--
-- scripts/export_gltf_cube.py writes both files from one Blender scene: a
-- cube scaled, rotated and moved under a rotated, moved parent. Everything
-- else here is the same for both. Compare them with RT_VIEW=albedo, which
-- should be bit-identical: shaded renders differ in noise, not geometry, once
-- the OBJ's rounded vertices send one sample to a different triangle.

local source = os.getenv('GLTF_CUBE_SOURCE') or 'glb'

local scene = gr.node('root')

local ground = gr.nh_sphere('ground', {0, -1000, 0}, 1000)
ground:set_material(gr.lambertian{ kd = {0.6, 0.6, 0.6} })
scene:add_child(ground)

local cube
if source == 'obj' then
  cube = gr.mesh('cube', 'assets/models/gltf_cube.obj')
else
  cube = gr.gltf('cube', 'assets/models/gltf_cube.glb')
end
cube:set_material(gr.lambertian{ kd = {0.8, 0.3, 0.2} })
scene:add_child(cube)

local sun = gr.light({6, 10, 4}, {0.9, 0.9, 0.9}, {1, 0, 0})

local eye    = {7.0, 5.0, 6.0}
local lookat = {1.1, 2.3, -0.5}

gr.render{
  root = scene, output = 'renders/gltf/gltf_cube_' .. source .. '.png',
  width = 480, height = 360,

  eye = eye,
  view = {lookat[1] - eye[1], lookat[2] - eye[2], lookat[3] - eye[3]},
  up = {0, 1, 0}, fov = 40,

  ambient = {0.3, 0.4, 0.6},
  lights = { sun },

  samples = 16,
}
