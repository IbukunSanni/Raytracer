# Raytracer

A physically based CPU path tracer in C++, with scenes described in Lua.

**Live:** [ibukunsanni.github.io](https://ibukunsanni.github.io/), my
portfolio, with a WebGPU viewer of the Stanford dragon and this renderer's
measured results.


![Two spheres on a checkered floor: one wearing a four-colour orientation grid, one wrapped in a global map of Jupiter](docs/images/textures/step9-03-image-textures.png)

<sub>Jupiter map: "Merged Cassini and Juno global map of Jupiter", processed by
Björn Jónsson. NASA / JPL-Caltech / SSI / Southwest Research Institute / Malin
Space Science Systems / Italian Space Agency (ASI) / Italian National Institute
for Astrophysics (INAF) / JIRAM / Björn Jónsson,
[CC BY 3.0](https://creativecommons.org/licenses/by/3.0/)
([source](https://www.planetary.org/space-images/merged-cassini-and-juno)).
Wrapped onto a sphere and rendered.</sub>

## Strong similarity with Cycles

### **Matches Blender's Cycles.**
A textured OBJ rendered in my raytracer and then in Cycles, 256 samples.


![Left: this renderer. Middle: Blender Cycles. Right: their difference, four times brighter.](docs/images/textures/step9-06-smg-gun-vs-blender.png)

<sub>Left: this renderer. Middle: Cycles. Right: the difference. Model:
"SMG GUN Remastered" by
[ROHIT3DMODELS](https://sketchfab.com/3d-models/smg-gun-remastered-2e9bf758703847c88d854fa204384203),
[CC-BY-4.0](http://creativecommons.org/licenses/by/4.0/)
([source](https://sketchfab.com/3d-models/smg-gun-remastered-2e9bf758703847c88d854fa204384203)).</sub>

## Render from Blender

Pick **Raytracer** as Blender's render engine, press F12, and this renderer
draws the open scene inside Blender. The add-on exports the scene as glTF, runs
the renderer on it, and reads the float image back.

![An orange drone with dark blue propellers on a pale blue floor](docs/images/blender/addon-f12-drone.png)

<sub>Rendered with F12 in Blender 5.0. Model: "Drone" by
[NateGazzard](https://poly.pizza/m/DNbUoMtG3H),
[CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).</sub>

**Install** (tested in Blender 5.0 on Windows):

1. [Build the renderer](#build-and-run).
2. Zip the folder `blender/raytracer_engine`, then choose the zip in *Edit >
   Preferences > Add-ons > Install from Disk*.
3. In the add-on's preferences, set *Renderer* to the built executable
   (`build/raytracer.exe` on Windows).
4. Choose *Raytracer* under *Render Properties > Render Engine*, and press F12.

**v1 does:** stills and animations (Ctrl+F12), samples and bounces, progress,
Esc to cancel; point, spot, sun and area lights; base colour, metal, glass and
emission.

**Not yet:** viewport rendering, normal maps, roughness and emission textures,
the full Principled BSDF, and image-based world lighting.

## Write-ups

- [Apparently, Bland 2D Grey Squares Are Important to My 3D Renderer](https://dev.to/ibukunsanni/apparently-bland-2d-grey-squares-are-important-to-my-3d-renderer-21fo):
  the white furnace test, and what failing it looks like.
- [A Hexagonal Aperture Would Break Every Diffuse Surface in My Renderer](https://dev.to/ibukunsanni/a-hexagonal-aperture-would-break-every-diffuse-surface-in-my-renderer-3874):
  Malley's method, and a bug the furnace can't see.
- [My Renderer and Blender Painted the Same Gun](https://dev.to/ibukunsanni/my-renderer-and-blender-painted-the-same-gun-32af):
  textures from *Ray Tracing: The Next Week*, then a textured model checked
  against Blender's Cycles.

## Build and run

C++17 and CMake 3.16+. Every dependency is vendored under `third_party/`.
On Windows with MSYS2, add `-G "MinGW Makefiles"` to the first command.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j
./build/raytracer assets/scenes/macho-cows.lua    # run from the repo root
ctest --test-dir build -j 8 --output-on-failure   # tests, in parallel
```

Output file, resolution and camera come from the scene's `gr.render` call.
To write a scene, copy [`assets/scenes/template.lua`](assets/scenes/template.lua).
Image textures not present will render a grey-white placeholder.

## Provenance and licensing

Began as assignment 4 of Waterloo's CS488 and has transformed into something more.

Licensed under the [Apache License 2.0](LICENSE). Two exceptions:

- Files headed `Termm--Fall 2020` started as the CS488 course framework. The
  original framework code is the course's, not mine to license.
- Everything under `third_party/` keeps its own licence: doctest, GLM, lodepng
  and Lua 5.3.1.
