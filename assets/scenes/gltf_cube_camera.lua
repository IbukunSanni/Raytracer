-- The Blender cube seen through the camera exported beside it.
--     ./build/raytracer assets/scenes/gltf_cube_camera.lua
--
-- The geometry and the camera come from one .glb, so they share its axes.
-- The camera frames the cube as gltf_cube.lua's hand-written one does, and
-- everything else is the same, so with RT_VIEW=albedo the two renders should
-- match. Cycles renders gltf_cube_camera.blend, the scene that was exported.

local path = 'assets/models/gltf_cube_camera.glb'

local scene = gr.node('root')

local ground = gr.nh_sphere('ground', {0, -1000, 0}, 1000)
ground:set_material(gr.lambertian{ kd = {0.6, 0.6, 0.6} })
scene:add_child(ground)

local cube = gr.gltf('cube', path)
cube:set_material(gr.lambertian{ kd = {0.8, 0.3, 0.2} })
scene:add_child(cube)

local sun = gr.light({6, 10, 4}, {0.9, 0.9, 0.9}, {1, 0, 0})

local eye, view, up, fov = gr.gltf_camera(path)

gr.render{
  root = scene, output = 'renders/gltf/gltf_cube_camera.png',
  width = 480, height = 360,

  eye = eye, view = view, up = up, fov = fov,

  ambient = {0.3, 0.4, 0.6},
  lights = { sun },

  samples = 16,
}
