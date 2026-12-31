# Raytracer — status and roadmap

The plan is a **staircase**: each step has an exit criterion you can point at
and say "done". Do not start the next step until the current one's criterion
passes. Scope and dates live in `ENGINEERING.md`; this file says what each step
is, how it is scored, what was measured and why, and what went wrong on the
way.

**How each step is laid out.** Every step opens with an *at a glance* table
(goal, exit criterion, status, headline result), then an *issues and fixes*
table you can scan in ten seconds, then the detail: what was built, what was
measured and why, and the full story of each issue. Read the tables to know
where things stand; read the detail when writing a post or touching the code.

---

## Status

**Now (31 December):** step 7 and the [Blender
add-on](#blender-render-engine-add-on) are built, and add-on v1 is being
merged. Next are its demo and article, then the GPU port from 18 January: this
renderer's BVH traversal, in WebGPU compute and then Vulkan. Dates are in
[`ENGINEERING.md`](ENGINEERING.md#the-next-ten-weeks-4-january----12-march-2027).

**Before that (locked 9 November through 20 December; `ENGINEERING.md`, "Revised 9
November"):** **this week's exit was met on 9 November.** The mixture density
from *Ray Tracing: The Rest of Your Life* ([step
11](#step-11--multiple-importance-sampling)), written by hand, makes the book's
Cornell box 8.0× more efficient than BSDF sampling at equal time, converging to
the same image within noise, and the furnace with a lamp stays at the sky.
Chapter 12's last pieces were built the same day: sphere sampling, aiming at
shapes that give off no light, and the NaN guard. **Part 4, the speed article, was
published 24 November**, a week late ([dev.to](https://dev.to/ibukunsanni/making-it-fast-time-for-some-optimization-2n42);
every step re-measured on the two Cornell boxes 13 November, [under Next Week
10](#the-ladder-on-the-two-cornell-boxes-13-november)). The [portfolio
site](#portfolio-site), planned for 23 November to 6 December, was already
live on 10 November, so nothing was locked from 25 November. **From 25
November to 20 December: [step 7](#plan-25-november----20-december) (glTF)
and the [Blender render-engine add-on](#blender-render-engine-add-on)**, chosen
24 November (`ENGINEERING.md`, "Revised 24 November"). The first piece is
point-light falloff, on 25 November. *Ray Tracing: The
Next Week* is finished: chapter 10 and its top-level BVH were done 3 November,
and the book's frame renders in 154 s. The rest of [making it
fast](#making-it-fast) (tiles, stratified samples, NEE, the denoiser, the
animation) waits until after 20 December. Earlier: the deadline's scope was met
on 9 October (steps 4, 5, 8 and 9); part 1 was published 21 October, part 5
(textures) 29 October and part 4 (speed) 24 November.
**Deadline:** 10 October 2026 (moved twice) — **met 9 October.** The other posts
and step 12 have no dates yet; see `ENGINEERING.md`.

| Step | Topic | Status | Headline |
|---|---|---|---|
| 0 | [Unblock](#3-step-0--unblock) | ✅ | 2048² renders; builds under GCC and MSVC |
| 1 | [Pixel jitter + accumulation](#step-1--pixel-jitter--accumulation-buffer) | ✅ | Snapshot at any spp; RMS 0.820 → 0.083 |
| 2 | [Linear colour pipeline](#step-2--linear-color-pipeline) | ✅ | Raw linear dump; swappable tone map |
| 3 | [BSDF interface + furnace](#step-3--bsdf-interface--furnace-test) | ✅ | Albedo-1 sphere invisible in the furnace |
| 4 | [Refraction and reflection](#step-4--refraction-and-reflection) | ✅ 13 Sep | Caustic core **1.98×** the floor |
| 5 | [Thin-lens camera](#step-5--thin-lens-camera) | ✅ 22 Sep | In focus **0.99×** pinhole sharpness, out of focus 0.32× |
| 8 | [BVH](#step-8--bvh) | ✅ 9 Oct | `macho-cows` **204×**, `cornell_box` **304×**; recursive = iterative, explained |
| 9 | [Textures](#step-9--textures) | ✅ 9 Oct | Textured SMG gun vs Cycles: mean colour within **0.02/255** |
| NW 2 | [Motion blur](#step-12--instancing--motion-blur) | ✅ 23 Oct | Moving spheres, shadows at the right instant; swept distance within 2% of prediction |
| NW 5 | [Perlin noise](#next-week-5--perlin-noise) | ✅ 27 Oct | Gradient noise, turbulence and the book's marble; seeded, so the pattern belongs to the scene |
| NW 6 | [Quads](#next-week-6--quads) | ✅ 28 Oct | A parallelogram primitive, both faces shaded; the book's five-quad scene; four planted bugs each caught by a test |
| NW 7 | [Lights](#next-week-7--lights) | ✅ 28 Oct | Emissive quads and spheres; the empty Cornell box, kept as the "before" image for NEE |
| NW 8 | [Instances](#next-week-8--instances) | ✅ 29 Oct | No new C++: node transforms already move the ray; the two-block Cornell box from a Lua `box()` |
| NW 9 | [Volumes](#next-week-9--volumes) | ✅ 30 Oct | `ConstantMedium` and `Isotropic`; the ray carries the `Rng`; no cosine inside a volume |
| NW 10 | [The final scene, and the top-level BVH](#next-week-10--the-final-scene-and-the-top-level-bvh) | ✅ 3 Nov | Final scene **106×**, smoke box **3.14×**, same images; the book's frame at 1,000 spp in **2 min 34 s**, about 4.2 hours before |
| 12 | [Instancing + motion blur](#step-12--instancing--motion-blur) | 🔨 motion blur ✅ 23 Oct (NW 2); rest after 20 Dec | Still to come: transforms interpolated over the shutter, and an animated sequence from Blender |
| RotYL | *The Rest of Your Life*: [light sampling](#step-10--emissive-geometry--next-event-estimation), [mixture densities](#step-11--multiple-importance-sampling) | ✅ 9 Nov: exit met | The mixture on the book's Cornell box: **5.0×** less variance per sample at **0.63×** the time, so **8.0×** at equal time; the same image within 0.9 standard errors |
| — | Part 4, the speed article ([outline](ENGINEERING.md#the-parts)) | ✅ published 24 Nov, [dev.to](https://dev.to/ibukunsanni/making-it-fast-time-for-some-optimization-2n42); every step re-measured 13 Nov on the two Cornell boxes | [Every step on the two Cornell boxes](#the-ladder-on-the-two-cornell-boxes-13-november): the blocks **3.10×** and the vehicles **705×** per sample at 20 threads; ≈28× and more than 6,000× from one thread with no optimisations; images byte-identical throughout |
| — | [Making it fast](#making-it-fast) | ⏸ after 20 Dec; rung 2 ✅ 3 Nov, from NW 10 | Every remaining speed-up measured on the same scenes: tiles, stratified samples, NEE, the denoiser |
| 7 | [Triangle meshes + glTF](#step-7--triangle-meshes--gltf) | ✅ 4 Dec, [plan](#plan-25-november----20-december) | Meshes, camera, materials and lights from a `.glb`; one point light within **0.1%** of Cycles |
| — | [Blender render-engine add-on](#blender-render-engine-add-on) | ✅ v1 built 9 Dec | F12 inside Blender shows this renderer's exact pixels; animation, progress and Esc; every Blender light type |
| — | [GPU port](ENGINEERING.md#the-next-ten-weeks-4-january----12-march-2027) | Planned, from 18 Jan | BVH traversal in WebGPU compute, then Vulkan; the hits must match the CPU's |
| 6, 10, 11 | [Deferred](#5-deferred-past-the-deadline) | 10, 11: 🔨 from 4 Nov, in *The Rest of Your Life* · 6: ⏸ after 20 Dec | Tiles, NEE, MIS |
| — | [Portfolio site](#portfolio-site) | ✅ v1 live 10 Nov, pieces 1–5 | WebGPU dragon viewer, 60 fps, picking |

✅ done · 🔨 in progress · ◇ stretch goal · ⏸ after the deadline

## Contents

1. [Working commands](#1-working-commands)
2. [The renderer today](#2-the-renderer-today)
3. [Step 0 — unblock](#3-step-0--unblock)
4. [The staircase](#4-the-staircase): steps 1, 2, 3, 4, 5, 8, 9, *Next Week* 5 and 6, 12
5. [Deferred past the deadline](#5-deferred-past-the-deadline): making it fast, steps 6, 7, 10, 11, tools, the portfolio site
6. [How measurements are taken](#6-how-measurements-are-taken), and the old baselines
7. [Off-staircase backlog](#7-off-staircase-backlog)
8. [Repo notes](#8-repo-notes)

---

## 1. Working commands

Standalone repo — every dependency is vendored under `third_party/`.

```bash
export PATH="/c/msys64/mingw64/bin:$PATH"      # MinGW, on Windows

cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j 8
```

Scenes resolve `assets/...` relative to the working directory, so run from the
repo root:

```bash
./build/raytracer assets/scenes/simple.lua             # 5 spheres, fast smoke test
./build/raytracer assets/scenes/macho-cows.lua         # 17.4k triangles
./build/raytracer assets/scenes/final_animation.lua    # 85-frame animation
./build/raytracer assets/scenes/caustic.lua            # sun through a glass ball
```

**Verification and debugging:**

```bash
BVH_VERIFY=1 ./build/raytracer assets/scenes/hier.lua           # BVH vs linear scan, every ray
BVH_TRAVERSAL=linear ./build/raytracer ...                      # linear | recursive | iterative
BVH_SPLIT=sah ./build/raytracer ...                             # median | sah
RT_STATS=1 RT_LOG=off,geom:debug ./build/raytracer ...          # counts: rays, nodes, triangles
RT_THREADS=1 ./build/raytracer ...                              # one thread: ordered logs
RT_VIEW=normal ./build/raytracer ...                            # normals as RGB, no shading
RT_VIEW=albedo ./build/raytracer ...                            # surface colour, no shading
RT_VIEW=uv ./build/raytracer ...                                # (u, v) as red and green
scripts/bench_bvh.sh -s "median sah" -p 4 cornell_box rtiow_final   # ~1 min
RT_SPP=4 ./build/raytracer ...                                  # override samples per pixel
RT_MIXTURE=1 ./build/raytracer ...                              # half of each diffuse bounce aimed at the lamps and set_sampled shapes (quads, spheres), half from the material
scripts/stitch_animation.sh renders/final_animation/bkeytest_frame_ 24 animation.mp4
```

`RT_THREADS` changes the image as well as the speed: each band seeds its RNG
from its thread index. Compare hashes only at the same thread count.

**Logging**, via the environment rather than a rebuild — see `REFERENCE.md` for
the full grammar:

```bash
RT_LOG=off            ./build/raytracer assets/scenes/simple.lua
RT_LOG=debug          ./build/raytracer assets/scenes/simple.lua
RT_LOG=off,geom:debug ./build/raytracer assets/scenes/macho-cows.lua
RT_LOG_FILE=run.log   ./build/raytracer assets/scenes/simple.lua
```

**Tests and style:**

```bash
ctest --test-dir build -j 8 --output-on-failure    # 3.5 s; 15.8 s serially
scripts/check_style.sh                    # report
scripts/check_style.sh --fix              # rewrite the formatting
cmake --build build --target style        # the same check via CMake
```

Style is the Google C++ Style Guide: `.clang-format` holds the formatting
rules and `.clang-tidy` the naming ones. A pre-commit hook
(`git config core.hooksPath .githooks`) catches formatting on staged files.
Style is checked locally only: GitHub builds and runs the tests
(`.github/workflows/build.yml`) but doesn't check style. See the Style section
of `REFERENCE.md` for the two documented `NOLINT` exceptions.

**Conventions.** Sources are listed explicitly in `CMakeLists.txt` rather than
globbed, so a new file must be added there — it will fail to link rather than
silently not build. Source files are `lower_case.cc` / `lower_case.h`, and
includes are written relative to `src/` — `#include "geometry/mesh.h"`.

---

## 2. The renderer today

A **path tracer** — iterative throughput walk, Russian roulette, crude next
event estimation from point lights:

- **Materials** behind one `Eval` / `Pdf` / `Sample` interface: Lambertian,
  normalised Blinn-Phong, mirror, rough metal, dielectric (exact Fresnel, TIR,
  η² scaling)
- **Lighting:** lat-long environment map, point lights with shadow rays
- **Camera:** thin lens with shaped apertures (disk, hexagon, star, heart,
  crown)
- **Geometry:** spheres, boxes, quads, OBJ triangle meshes, in a hierarchical scene
  graph — rays into local space, normals by inverse-transpose
- **Acceleration:** a per-mesh BVH, median or SAH split, recursive or iterative
  traversal, all selectable at run time
- **Output:** progressive accumulation in linear colour, tone-mapped once at
  write-out; Lua scenes; CSV-driven keyframe animation
- **Threads:** one per hardware thread (20 on this 14-core machine), static
  scanline bands
- Standalone build: no OpenGL, dependencies vendored

**Fixed along the way, before the staircase:** the 372× background-by-value
copy (28,316 ms → 76 ms, byte-identical); per-ray heap allocation in
`Sphere`/`Cube`/`NonhierBox`; per-thread `std::mt19937` replacing shared
`rand()`; the DoF/AA double-count that the `.1 *` fudge factor was hiding.

The three stubs step 8 inherited — `AABB::Hit()` returning `true`,
`BVH::Build()` leaving `built_` false, `BVH::Traverse()` never called — are all
real code since 5 October.

---

## 3. Step 0 — unblock

Not part of the staircase proper, but step 1 changes the render loop and step 2
changes write-out, so these were fixed while that code was already open.

| Issue | Symptom | Fix |
|---|---|---|
| Resolution capped | Segfault above 920×891 | Normalised, cover-scaled, clamped background lookup; renders at 2048×2048 |
| Built only under GCC | MSVC rejected `and`/`or` tokens and `polyroots.cc`'s `cbrt` | Both fixed; warning-free under GCC and MSVC |
| Double transform | Children of a `GeometryNode` transformed twice | Shared `ToLocal`/`ToWorld`, `HitChildren()`, regression test |

- [x] **Resolution is capped at 920×891 and segfaults above it.** The
      background centre-crop in `RayTraceRgb` indexed outside the decoded PNG
      when the render was larger than the texture:
      `offsetWidthIdx = bgWidthMid - cropWidthMid` went negative, unchecked.
      Verified: 512×512 fine, 920×920 and 1024×1024 both segfaulted. The
      background was about to be replaced by an environment light in step 3
      anyway.
- [x] **Portability: the code only built under GCC.** MSVC failed on the
      `and` / `or` alternative tokens and on `polyroots.cc` redefining `cbrt`
      (MSVC declares it dllimport, so redefinition is a hard error). Visual
      Studio's sampling profiler is therefore available for step 8's writeup.
      *The two builds do NOT render identically.* `Rng::Next` was made
      portable afterwards, taking the disagreement on `simple.lua` from 8.07%
      of pixels to 0.154%, but not to zero — see `REFERENCE.md`. Baseline and
      compare within one toolchain.
      *Correction:* `uint` was not an MSVC blocker as first diagnosed — it was
      a project typedef in `image.h`, not a MinGW type. It has been removed
      anyway, since a project-wide `uint` collides with the POSIX one.
- [x] **Latent: children of a `GeometryNode` are transformed twice.**
      `GeometryNode::IsHit` built `local_ray`, then handed it to
      `SceneNode::IsHit`, which applied the same inverse again — and both
      restored on the way out. `SceneNode::IsHit` also overwrote the hit
      material with the geometry node's own, clobbering a child's. No scene
      nested under a geometry node, so nothing was visibly wrong yet. The
      transform is now applied once via shared `ToLocal`/`ToWorld`, child
      traversal is factored into `HitChildren()`, and a regression test is in
      `tests/`.

---

## 4. The staircase

> **Note on shape.** Step 3 is the pivot. Steps 1–2 restructure the renderer
> you have. From step 3 onward you are building a **path tracer** —
> `Sample`/`Eval`/`Pdf`, the furnace test, next event estimation and MIS are
> all path-tracing machinery, and `PhongMaterial` (ad-hoc `kd`/`ks`/shininess,
> not energy-conserving, no pdf) gets replaced rather than extended. Steps 4,
> 10 and 11 all depend on that interface existing.
>
> *(Done. It was substitutive, exactly as warned: `PhongMaterial` is gone, and
> so are the recursive `glm::mix` reflection and the ad-hoc ambient term.)*

> **Note on order.** The steps are in **working order, not numeric order**,
> and keep their original numbers: `ENGINEERING.md`, `WALKTHROUGH.md` and
> cross-references in this file all name them, and renumbering would silently
> break every one.
>
> **In scope for 10 October 2026:** steps 4, 5, 8, 9, in that order, with step
> 12 as a stretch goal after them. (Moved from 30 September; see
> `ENGINEERING.md`.) Steps 6, 7, 10 and 11 are deferred to §5. The "do not
> start N+1 until N passes" rule is broken here on purpose — it still holds
> within the in-scope sequence.

---

### Step 1 — Pixel jitter + accumulation buffer

| | |
|---|---|
| **Goal** | Jitter the ray inside the pixel footprint; keep a running radiance sum and a sample count; divide at write-out. "Accumulate forever, snapshot anytime." |
| **Done when** | Edges are smooth, and an image can be dumped at any sample count without re-rendering. **Met.** |
| **Result** | RMS against the final image falls monotonically 0.820 → 0.083 (4 → 60 spp) |

**What was built.** `src/render/framebuffer.{h,cc}` holds a per-pixel `dvec3`
sum plus a sample count; `Resolve()` divides into an `Image` and is `const`, so
a snapshot never disturbs the accumulation. A pass adds one jittered sample to
every pixel.

- `samples` on the `gr.render` table — total samples per pixel. Was
  `gr.set_samples(n)`, retired once every render setting moved onto that table.
- `gr.set_snapshot_interval(n)` — writes `<out>_NNNNspp.png` as it goes.

**Measured, to prove snapshots are the same image converging:** a single 64
spp render emitted 16 images, and RMS against the final result fell
monotonically 0.820 → 0.083 (4 → 60 spp). The sphere silhouette goes from hard
stair-steps at 1 spp to a smooth gradient at 64.

**Left for later:**

- Jitter is **uniform**, not stratified. Stratified samples converge faster for
  the same count (§7 backlog).
- The sample count is global, not per pixel. Adaptive sampling will need
  per-pixel counts.
- Thread bands own disjoint rows, so `Add()` needs no atomics. Step 6 keeps
  tiles disjoint too, but recheck that assumption then.

Thread count now comes from `hardware_concurrency()` rather than a hardcoded
16, which is why timings improved slightly on a 14-core, 20-thread machine.

---

### Step 2 — Linear color pipeline

| | |
|---|---|
| **Goal** | Radiance stays linear internally; sRGB only at write-out; tone mapping a separate, swappable stage |
| **Done when** | Tone mapping can be disabled for a raw linear dump, and a 0.5 albedo surface under a 1.0 light reads 0.5 in linear, not 0.73. **Met.** |
| **Result** | `Image::SavePng` is the only place bytes are made |

**What was built.** `core/tone_map.{h,cc}` holds both stages: `Apply()` (`None`
/ `Reinhard` / `ReinhardExtended`; `ACES` is a stub) and `EncodeSrgb` /
`DecodeSrgb`. `Framebuffer::resolve` stays linear. The background PNG is
`DecodeSrgb`'d on input, replacing the old flat `0.3` scale.

- `gr.set_tonemap{ operator=, exposure=, white_point=, srgb= }` — all optional;
  `srgb = false` is the raw linear dump.
- `tests/scenes/tonemap_probe.lua` checks both dumps stay consistent.

**Issue found:** at the time the probe read ~0.375, not 0.5 — the always-on
reflection `glm::mix` blended in 25% black. Step 3's BSDF removed it.

---

### Step 3 — BSDF interface + furnace test

| | |
|---|---|
| **Goal** | Define `Sample(wo, rng) -> {wi, throughput, pdf}`, `Eval(wo, wi)`, `Pdf(wo, wi)` before there are many materials; port diffuse; build the furnace test (uniform environment of radiance 1, albedo-1 diffuse sphere) |
| **Done when** | The sphere is invisible against the background. Darker means losing energy; brighter means double-counting. **Met.** |
| **Result** | Energy conservation proven at two levels: integrated BSDF tests and rendered furnace scenes |

**What was built.** `Material` is now a pure BSDF interface (`Eval` / `Pdf` /
`Sample`), implemented by `LambertianMaterial` and `BlinnPhongMaterial` — the
latter a normalised `(n+2)/8π` lobe with luminance-weighted two-lobe sampling,
so `gr.material` is energy-conserving for `kd + ks ≤ 1`. `RayTraceRgb` is an
iterative throughput walk with Russian roulette; the recursive `glm::mix`
reflection, the ad-hoc ambient term and the whole Blinn-Phong inline block are
gone.

Both materials are reachable from Lua as `gr.lambertian{ kd = ... }` and
`gr.blinn_phong{ kd = ..., ks = ..., shininess = ... }`, with `gr.material`
kept as a deprecated positional alias so existing scenes load unchanged.

**How it is verified, at two levels:**

- **`tests/bsdf_test.cc`** (its own CMake target) integrates the BSDFs
  directly, with tolerances at 4 standard errors computed by Welford from the
  run itself. White-furnace ρ = 1, `E[cosθ] = 2/3` for the cosine sampler, and
  energy conservation across five `kd`/`ks`/exponent cases at three angles of
  incidence. Two of the checks tie `Sample()` to `Pdf()` without the
  cancellation trap — the obvious `f·cos/p` estimator is degenerate for a
  Lambertian and returns the albedo even if the sampler is broken. Deleting the
  half-vector Jacobian fails the sampler checks, so the tests bite.
- **`tests/scenes/furnace.lua`** is the criterion: uniform 255 at radiance 1,
  uniform 128 at radiance 0.5. The second render exists because 255 clips,
  which would hide a too-bright result. `FURNACE_MATERIAL` picks the material,
  so the same scene is the criterion for the diffuse, the mirror and the metal.

**Issues found:**

| Issue | Why it matters | Resolution |
|---|---|---|
| 11 of 12 scenes had `kd + ks > 1` (`simple.lua` worst, 1.7 in green) | Harmless under Whitted shading; compounds every bounce under a path tracer | Scene load now warns per channel |
| Diffuse divided by π | Diffuse went from `kd·N·L` to `(kd/π)·N·L`, so every scene's lights were scaled by π; specular gained `(n+2)/8π` instead, so highlights are stronger than before | No single factor fixes both — that is what an energy-conserving lobe does |
| Blinn-Phong dim at grazing | ρ = 0.835 at 0° but 0.056 at 80° (`ks = 0.9, n = 50`); 15% of samples at 80° fall below the horizon | Expected: no Fresnel, no multiple scattering. MIS (step 11) would recover the lost samples |

**Carried forward:** the background is now a lat-long environment map sampled
by ray direction (`gr.set_background`), so it lights the scene rather than just
backing it. An empty path means `ambient` is a uniform environment. The old
screen-space lookup could not work for bounce rays, which have no pixel.

---

### Step 4 — Refraction and reflection

| | |
|---|---|
| **Goal** | Dielectrics (Snell, TIR, Fresnel), smooth metal, rough metal, all through step 3's interface |
| **Done when** | A glass sphere shows caustics and correct TIR at grazing angles, and an albedo-1 dielectric is invisible in the furnace |
| **Status** | **Closed 13 September 2026.** Every rung ticked; caustic measured |
| **Result** | Caustic core **1.98×** the open floor, **2.43×** the shadow annulus |
| **The lesson** | The furnace scores *energy*, never *direction*. Most of this step's bugs were direction bugs, so most of its tests had to be direct ones |

**Where you stand:** the dielectric reflects and refracts, splits between the
two by Fresnel, reflects totally past the critical angle, and scales the
transmitted weight by the relative η². Adding a material is a new `Material`
subclass plus a `gr.*` constructor and one row in `grlib_functions`;
`push_material` is the shared tail and `set_material` never learns the
concrete type.

`Refract()` satisfies Snell at every angle it is asked about, `Sample()` stops
asking past the critical angle, and the branch it takes is drawn with Fresnel's
probability. All three are held by `tests/bsdf_test.cc`, suite
`bsdf/dielectric`: fifteen crossings of glass in air and air in water, entering
and exiting, on both sides of each critical angle, plus a measured reflected
fraction against independently computed reflectance.

#### Issues and fixes at a glance

| Rung | What went wrong | Why | Fix |
|---|---|---|---|
| Mirror | Mirror sphere one code darker than its environment | `brdf·cos/pdf` divides out a cosine and multiplies it back; not exact in float | Specular hits multiply `brdf` straight into throughput |
| Rough metal | Planned as a density that passes the furnace — both halves false | No closed-form density; fuzz tips rays below the surface, where they are absorbed | Stays a delta; criterion is "loses energy, never gains any" |
| Transmit only | Transmitted rays self-hit their own surface | Bounce origin always nudged outward along the normal | Offset follows the scattered direction, and is scale-relative |
| Transmit only | Furnace passes with TIR demonstrably broken | Throughput 1 in a uniform environment: blind to direction | A direct `Refract()` test |
| `Refract()` test | Planned "unit length" tell useless | `Sample()` normalises, so a wrong-length vector arrives as a wrong *direction* | Length asserted on the helper; hemisphere and Snell through the material |
| `Refract()` test | TIR condition tested `index_`, not `index_ratio` | Reciprocals entering, equal exiting: half right | Fixed; 10 assertions failed on exactly 4 crossings |
| TIR | Past the critical angle, a 1.15–1.48-length tangent was normalised into a skimming ray | `Refract()` clamped instead of refusing | `Sample()` decides before calling |
| TIR | The measurement swept only *exiting* glass | One direction of a two-direction interface | `glass_spheres_TIR.lua`: an air bubble in water |
| Fresnel | Schlick wrong at both ends: 92% reflection off a non-interface at 89°, flat 0.04 then a jump at the critical angle | An approximation used outside its range | Exact dielectric Fresnel equations |
| Fresnel | Furnace failed **dark** (`lo = 233` vs 254) | Schlick's grazing 0.92 kept rays rattling inside until `kMaxDepth` | Exact Fresnel |
| Fresnel | A TIR test passed by luck | Single seeded draw on a now-probabilistic branch | Statistical cases over 200k draws |
| η² | Sign predicted backwards | Renderer transports importance, not radiance (Veach) | Entering darkens by 1/η², leaving brightens by η² |
| η² | Furnace blind to the factor; sign-flipped build **byte-identical** to none | Roulette's `q = min(0.95, max(throughput))` clamps both | Sign scored in `bsdf_test.cc` only; furnace asserts the frame mean |
| η² | A delta-contract test passed by luck | `brdf == 1` on one seeded draw | Uses the two crossings that weigh 1 either way |
| Caustic | Point lights and uniform skies cannot make one | NEE occlusion discards the caustic path; uniform in, uniform out | A small sun in the environment map |
| Caustic | Standing advice to raise `kRrStartDepth` was wrong | Roulette kills *low* throughput; caustic paths are bright | Measured: 1.98× and 12.2% noise at depth 3 and 8 alike |

#### Two ideas the rungs rest on

**A dielectric reflects AND refracts.** Not one or the other. At every
interface Fresnel splits the energy: a fraction `R(θ, η)` reflects, `1 - R`
transmits, and `R` climbs toward 1 at grazing incidence until total internal
reflection makes it exactly 1. Glass that only refracts has no highlights and
no bright rim, and looks wrong on sight.

The transmitted half breaks an assumption both diffuse materials share:
`LambertianMaterial::eval` and `BlinnPhongMaterial::eval` return black when
`dot(normal, out) <= 0`, treating the far side of the surface as *no
contribution*. For a dielectric that direction is legitimate, so the guard has
to compare the sidedness of `view_dir` and `out` rather than assume they match.

**Specular lobes are delta distributions**, and no `float` pdf can say
"infinite here, zero everywhere else". The convention: `IsSpecular()` marks the
material, `Eval()` and `Pdf()` return 0, and `Sample()` returns `pdf = 1` with
the whole weight in `brdf`, which the renderer applies unmodified. Returning 0
is correct rather than a cop-out — next event estimation can never land on a
delta lobe, for the same zero-measure reason BSDF sampling can never hit a
point light.

#### The rungs, in detail

Each rung builds, renders, and has its own pass/fail signal — the finished
dielectric was not written in one go.

- [x] **Perfect mirror.** No refraction at all: `Sample()` reflects `view_dir`
      about `normal` and returns `pdf = 1` with `brdf = albedo`. This rung
      exists to force the delta-pdf plumbing while nothing else is moving.
      *Signal:* an albedo-1 mirror sphere in the uniform furnace must be
      **invisible**, since it reflects radiance 1 from every direction.
      **— met.**

      `IsSpecular()` joins the `Material` interface, defaulting to `false`,
      and `renderer.cc` branches on it to multiply `brdf` straight into the
      throughput. The general `brdf * cos / pdf` estimator would divide out a
      cosine and multiply the same one back; that round trip is not exact in
      float, and the drift left the mirror one code darker than its
      environment. Lua: `gr.mirror{ albedo = {...} }`.

      `MeasureSampler()` assumes a density, so it now skips a specular
      material rather than false-failing on it, and `CheckDeltaContract()`
      asserts the real invariant: `pdf == 1` and `brdf == albedo` exactly, on
      every draw. `tests/scenes/furnace.lua` with `FURNACE_MATERIAL=mirror`
      renders at radiance 1 and 0.5, both perfectly uniform
      (`min == max == 255` and `128`).

- [x] **Fuzzy reflection (rough metal).** A specular lobe centred on the
      mirror direction, widened by a fuzz parameter. Placed right after the
      mirror, because it needs none of the dielectric machinery: no Fresnel
      split, no Snell transmission, no TIR — just the reflection half,
      blurred. **— met.**

      `MetalMaterial` draws `normalize(reflect(in, normal) + fuzz * u)` for a
      uniformly random unit `u`. Displacing a unit vector by `fuzz` and
      renormalising sweeps a cone of half-angle `asin(fuzz)` — the tangent
      from the origin to the offset ball bounds the lean — which is what makes
      `fuzz = 1` the widest lobe and why the constructor clamps to `[0, 1]`.
      Reachable from Lua as `gr.metal{ albedo = {...}, fuzz = f }`.

      **Planned wrong in two ways, both worth keeping.** This rung was written
      as *a real density, not a delta, so `MeasureSampler()` applies to it
      unmodified*. Both halves are false: there is no closed-form density to
      return, so the lobe stays a delta and `CheckDeltaContract()` is what
      applies. A density would need a real microfacet distribution, which is a
      different rung entirely.

      The predicted signal was *still passes the furnace at every fuzz value*.
      It does not, and should not. A wide enough perturbation tips the
      scattered direction into the surface; that ray is absorbed, reported as
      `pdf = 0`, and ended by the renderer's `pdf <= 0` guard. A rough metal
      therefore loses real energy and is **darker at its silhouette**, so the
      criterion is *loses energy, never gains any* rather than invisibility.
      Only `fuzz = 0` is invisible in the furnace, and that is the mirror.

- [x] **Make the skeleton reachable, and transmit only.** No Fresnel yet. Fix
      the `Refract()` sign, return `brdf = 1` with `pdf = 1`, bind
      `gr.dielectric{ ior = ... }`, and add a `dielectric` entry to
      `furnace.lua`. **Make the surface offset sign-aware** — `renderer.cc`
      nudged the bounce origin to `hit_point + N * kEpsilon`, always outward,
      which put a transmitted ray on the wrong side of its own surface and let
      it immediately self-hit. It must follow the scattered direction, not the
      normal. That is the only renderer-side change: the `dot(normal, out) <= 0`
      guard lives in the two diffuse `Eval`s, which a delta dielectric never
      calls, and the `pdf <= 0` break passes a `pdf` of 1 through untouched.
      **— met.** `assets/scenes/glass_spheres.lua` reaches it, and the offset
      is now scale-relative as well as sign-aware, for a reason that had
      nothing to do with dielectrics.

      **The predicted signal was met, and the reasoning behind it was still
      wrong.** It read as though `index = 1.0` were the weak case and a higher
      index would test more. It is not: at `ior = 1.5`, with TIR demonstrably
      broken, the furnace still renders 65536 of 65536 pixels at exactly 128.
      A dielectric's throughput is identically 1 and the environment is
      uniform, so *every* scattered direction returns the same radiance. The
      furnace is an energy test and it is structurally blind to direction
      errors for this material — at any index. Raising it would buy false
      comfort, which is why `furnace.lua` keeps 1.0 and says so.

      The consequence is a split, not a blanket failure. The furnace still
      scores *energy* errors on the rungs below, but not uniformly: a missing
      η² factor cancels over any path that both enters and leaves the glass,
      and the η² rung measured that it does not surface on the paths that die
      inside either. What the furnace can never score is a *direction* error,
      and TIR and Snell are exactly that. Those need a signal it cannot give.

- [x] **A direct test for `Refract()`.** First, because it is what scores the
      rungs after it. Sweep incidence angles entering and exiting, and assert
      unit length, Snell below the critical angle, and the correct hemisphere
      above it. A dozen lines, no renderer, and the only check that failed at
      the time. *Signal:* it fails on the old TIR handling before it passes on
      the fixed one — the same standard the half-vector Jacobian was held to
      in step 3. **— met**, and it found more than it was written for.

      **The predicted failure and the actual failure were different
      failures.** The plan named unit length as the tell, which is true of
      `Refract()` and useless through `Sample()` — `Sample()` calls
      `glm::normalize` on the result, so the long tangent vector reaches the
      caller as a perfectly unit direction pointing the wrong way. Length is
      now asserted on the helper directly, for the crossings where Snell has a
      solution; through the material, the assertions that bite are hemisphere
      and Snell's angle. A test written one layer too high would have passed
      on the broken code.

      It also caught a **second error nobody had looked for**: the TIR
      condition tested `index_` where it needed `index_ratio`. Those two are
      reciprocals on the way in and equal on the way out, so the line read as
      correct while being half correct — right in every exiting case, wrong in
      every entering one. Ten assertions failed, on exactly four crossings,
      and no others.

- [x] **Total internal reflection.** When `sin²θt > 1`, reflect entirely.
      Small in code, but a **correction, not an addition**: `Refract()` used to
      clamp the parallel term to zero past the critical angle and return the
      perpendicular component alone, a tangent vector of length 1.15 to 1.48
      that `Sample()` normalised into a ray skimming along the surface.
      *Signal:* the direct test above, not the furnace — which passes either
      way. **— met.** `Sample()` now decides before calling, and `Refract()` is
      documented as having no answer above the critical angle rather than
      being made to invent one.

      **The measurement this rung was written from was one-sided.** The table
      swept glass at η = 1.5 *exiting*, which is the direction the condition
      happened to get right, so it established that TIR was mishandled without
      touching the case that was mishandled worse. The entering direction was
      never sampled, and that is where a ray was being mirrored at any angle
      past 41.81° — across 55% of a sphere's projected disc, since
      `sinθ = r/R`. Sweeping one direction of a two-direction interface is the
      general form of the mistake.

      `assets/scenes/glass_spheres_TIR.lua` uses `ior = 1/1.33`, an air bubble
      in water, where the critical angle is reached going **in** rather than
      out — the mirror image of the glass case, and the half the old table
      missed. It now renders as a crescent with a dark rim instead of a washed
      out smear.

- [x] **Fresnel split.** Choose between the two branches with probability
      `R(θ)` rather than always transmitting. Both branches already existed
      and were tested, so this rung is the choice and nothing else — **do not
      absorb the remainder.** An earlier draft had the non-reflected fraction
      go to black, which made sense when transmission did not exist; doing it
      now would delete working physics to stage a picture that is deliberately
      wrong. It is also what finally uses `Sample()`'s `rng`, unused since the
      material was written. **— met**, with one instruction overturned.

      *Signal planned:* **not the furnace.** Both branches carry throughput 1,
      so any mixture of them returns radiance 1 in a uniform environment — the
      same blindness the transmit-only rung ran into. Count draws instead: the
      reflected fraction over many samples must match `R(θ)`, near 0.04 at
      normal incidence for `ior = 1.5` and climbing to 1 at grazing.

      **Schlick was the wrong primitive, and this rung named it in the
      title.** It is accurate for a typical interface at moderate angles and
      wrong at both ends of the range this material actually spans. At
      `index_ratio` 1 there is no interface and R must be 0 everywhere;
      Schlick returns `r0 + (1 - r0)(1 - cosθ)⁵`, which climbs to 1 at grazing
      whatever `r0` is, so it reflects 92% of rays at 89° off a surface that
      is not there. Approaching the critical angle from inside it stays flat
      near 0.04 and then hands over to a TIR branch at 1.0.

      **Schlick takes the cosine on the thinner side, and that is not always
      the incident one.** It is derived for a ray entering the denser medium;
      fed the incident cosine on the way *out* of glass it returns ≈0.04 right
      up to the critical angle and then hands over to a TIR branch that
      reflects everything — a step from 0.04 to 1 with nothing in between,
      which renders as a hard ring. Evaluated on `cos θt` when
      `index_ratio > 1` it climbs to exactly 1 as `θt → 90°`, meeting the TIR
      branch continuously because that limit *is* the critical angle. The
      ring is the signal: if the rim has an edge, the wrong cosine went in.
      Leaving glass at η = 1.5, critical angle 41.81°:

          thetaI   Schlick(cos_i)   Schlick(cos_t)   exact Fresnel
            0.0       0.0400           0.0400          0.0400
           35.0       0.0402           0.0672          0.0861
           40.0       0.0407           0.2456          0.2453
           41.8       0.0410           0.9075          0.8908

      The middle column is the one that meets the TIR branch. The left column
      is flat across the whole approach and then jumps.

      **The fix: the exact dielectric Fresnel equations.** They fix both ends
      and cost a `sqrt` and two divides on a lobe evaluated once per bounce.
      They also delete the `cos θt` correction this rung used to prescribe:
      the exact form takes the incident cosine and handles either side itself,
      so the special case stopped existing rather than getting implemented.
      Leaving `brdf` at 1 on both branches stays right — choosing with
      probability R and weighting R/R cancels exactly.

      **The furnace did catch it, and the reason is worth keeping.** This rung
      predicted it could not, and the furnace still cannot score the *ratio*.
      What it caught was longer paths — Schlick reflecting ~0.92 at grazing
      sends rays rattling inside the sphere until they exhaust `kMaxDepth` and
      return black. The furnace failed **dark**, `lo = 233` against an
      expected 254. Roulette never got near them, because throughput never
      drops. A test can be blind to a quantity and still see what that
      quantity does to path length.

      **One test had been passing by luck.** The TIR case asserted
      `reflected == expected` from a single `DrawOnce` at a fixed seed. Once
      the branch became probabilistic that assertion was a coin flip, and it
      passed only because `Rng(85)`'s first draw happened to exceed R in all
      fifteen crossings. Three cases in the suite are now statistical, over
      200k draws each, and a sixth measures the split itself against
      reflectances computed outside the renderer — comparing `Reflectance()`
      to itself would agree however wrong it was. That case rejects Schlick on
      five rows, worst 0.387.

- [x] **η² radiance scaling across the interface.** Radiance is not invariant
      through refraction; it scales by the relative η². `brdf` was 1 on both
      branches, which is right for reflection and wrong for transmission.
      **— met.** The transmitted branch now carries `index_ratio²`, and
      `tests/bsdf_test.cc` sweeps it over every crossing in `kCrossings`.

      **The exponent came from the renderer, not from the physics.** "Radiance
      scales by η²" is about light travelling into the denser medium.
      `RayTraceRgb` starts at the camera and carries a throughput forward along
      the reverse path, so what it transports is importance, which scales as
      radiance's reciprocal — Veach's non-symmetry of refraction. Entering
      therefore *darkens* by 1/η² and leaving brightens by η², which is the
      opposite of what this rung predicted: the prediction was the physics
      statement applied to the wrong quantity.

      **The furnace prediction was wrong, and the reason is sharper than a
      near miss.** This rung expected the paths that die inside the glass to
      leave the entering factor uncancelled and come back bright. They cannot:
      a path that dies contributes nothing at all, so there is nothing for an
      uncancelled factor to scale. Every path that *does* reach the
      environment has crossed out as many times as it crossed in, so the mean
      is unchanged and the furnace is blind to this rung at any index — not
      narrowly, but exactly.

      **It is blind to the sign for a second and stronger reason.** With the
      sign flipped, the glass furnace is **byte-identical** to no η² factor at
      all. Russian roulette uses `q = min(0.95, max(throughput))`, so a
      throughput of 2.25 inside the glass and a throughput of 1 both clamp to
      0.95 — same draws, same stream, same image. The furnace never sees the
      factor, rather than seeing it and cancelling it. At `ior = 1.5`, 64 spp,
      radiance 0.5:

          variant                     full (255)   half (128)
            no η² (`brdf = 1`)        232–255      116–131
            η², sign flipped           232–255      116–131
            η², as shipped             216–255      108–141

      The third row is the only one that moves, and it moves in **both**
      directions: 1/η² drops the throughput below roulette's clamp, so paths
      inside the glass die more often and the survivors are boosted to
      compensate. Unbiased, noisier. So the invisibility criterion every other
      material meets would fail here on variance alone, and would be measuring
      roulette rather than the BSDF. `furnace.lua` gains a `dielectric_glass`
      entry and `render_test.cc` asserts its frame **mean** instead, which
      still catches a gross leak — applying the entering factor without the
      leaving one measures 98.5 against 128 — while claiming nothing about the
      sign. The sign is scored in `bsdf_test.cc` and only there.

      `assets/scenes/glass_spheres.lua` says the same thing away from the
      furnace: against the same scene rendered without the factor, the frame
      mean moves from 128.522 to 128.526 while single pixels move by as much
      as 65 bytes. Four thousandths of a byte of bias, and visible extra grain
      on the glass. Scored on a picture, this rung would have been called a
      no-op.

      **Square the index, not the ratio.** `1/(η·η)` times `η·η` is exactly 1
      in float at 1.5 and at 1.05, where `(1/η)·(1/η)` times `η·η` is not; it
      is never worse. It is also not universal — diamond at 2.417 lands one
      ulp short either way — so the round-trip test records that rather than
      claiming exactness for every index. This is the same concern that left
      the mirror one code darker than its environment in the first rung.

      **A test was passing by luck again, in the same way.** The
      delta-contract case asserted `brdf == 1` on a single seeded draw
      entering glass. Once transmission stopped weighing 1, that assertion was
      correct only when the seed happened to reflect. It now uses the two
      crossings that weigh 1 whichever branch they draw: index 1, which is not
      an interface, and a crossing past the critical angle, where only the
      reflected branch exists.

#### The caustic — the last criterion

**Measured, so "a caustic" is a number rather than an impression.**
`assets/scenes/caustic.lua`: a glass ball of radius 0.5 at `ior = 1.5`,
floating 0.3 above a diffuse floor, lit by a 4°-radius sun in a lat-long
environment map. A ball lens focuses at `nR / (2(n-1))` = 0.75 from its
centre, which lands the focus at `y = -0.45`, just above the floor at `-0.5` —
that is what makes the spot a point instead of a smear. Across the focal row at
512 spp:

    open floor        74.7
    shadow annulus    60.9     82% of floor
    caustic core     147.7    1.98x floor, 2.43x annulus

Dark ring, bright core. `docs/images/refraction/step4-caustic.png`.

**Getting a caustic at all took choosing the light source, and two of the
three options cannot carry one.** This is the part worth writing up:

- **A point light cannot.** The crude NEE loop in `RayTraceRgb` casts a shadow
  ray from the hit point to the light and skips the light if *anything* is in
  the way. A dielectric is "anything". So a point light behind glass produces a
  **shadow**, never a bright spot — the caustic path is precisely the one the
  occlusion test discards. Recovering it needs light-path methods (photon
  mapping, bidirectional), which are not merely deferred but absent from the
  plan entirely.
- **A uniform environment cannot**, for the furnace's exact reason: refraction
  redistributes uniform radiance into uniform radiance, so the focus carries no
  more energy than the floor beside it. `glass_spheres.lua` has a flat sky and
  shows no caustic, and that is correct behaviour, not a missing feature.
- **A small bright region in an environment map can**, because BSDF sampling
  can reach it: floor → diffuse bounce → glass → two refractions → sun.

**The standing warning about Russian roulette was wrong.** This section used to
say roulette was most likely to kill caustic paths and to raise `kRrStartDepth`
before doubting the BSDF. Rebuilt with `kRrStartDepth` at 8 instead of 3, the
same render gives core/floor of **1.98× either way**, floor noise of **12.2%
either way**, and the same frame time to within noise. Roulette kills paths by
*low throughput* — `q = min(0.95, max(throughput))` — and a caustic path is a
bright one: floor albedo 0.75, dielectric branches weighing about 1, so `q`
never falls near zero. The advice named the wrong mechanism.

**What the remaining noise is:** the sun subtends 0.0153 sr, so a
cosine-weighted diffuse bounce finds it about **0.49%** of the time, and BSDF
sampling is the only way to find it — next event estimation is step 10,
deferred. That is why 512 spp still grains. It is a sampling-strategy limit,
not a BSDF error, and step 10 is what fixes it.

#### Left open

- `assets/scenes/final_animation.lua:33` and `:37` call `gr.material` with
  **six** arguments — the trailing `0.0, 0.0, 1.0` and `0.4, 0.0, 1.0` look
  like reflectivity, transparency and IOR. Lua silently discards them and
  always has, so those two lines are lies in the scene file. Delete them, or
  make them real now that the dielectric constructor exists. The
  table-argument constructors (`gr.blinn_phong{...}`) would have rejected an
  unknown field; the deprecated positional `gr.material` still will not.

---

### Step 5 — Thin-lens camera

| | |
|---|---|
| **Goal** | Sample a point on the aperture, aim through the focal plane; expose the lens through the scene language |
| **Done when** | You can rack focus between a near and a far sphere |
| **Status** | **Done 22 September 2026, measured** |
| **Result** | The focused sphere holds **0.99×** and **1.01×** of its pinhole sharpness; the others fall to 0.32–0.60× |
| **The lesson** | The lens was the first code to use the camera basis as *directions*, and it exposed two old bugs the old code had cancelled out |

#### Issues and fixes at a glance

| Issue | Symptom | Cause | Fix and evidence |
|---|---|---|---|
| Camera basis mirrored | Invisible — the image still came out upright | `u` was screen left, `v` screen down; the old stepping cancelled both | `u = cross(w, up)`, `v = cross(u, w)`, signs written at the point of use |
| Half-pixel offset | Frame half a pixel off; sample window overhung the top-left | Stepped by `x`, `y` with no `+0.5`: sampled pixel corners | `+0.5`; asymmetry 0.592 → 0.054 at 6400 spp |
| `h / 2` in `size_t` | Odd heights truncated (225 → 112) | Integer division | Computed in float |
| Curved focal surface (prevented) | Off-axis spheres blur at the frame edges | Dividing by `length(pin_dir)`, not the axial component | Divide by `dot(pin_dir, w)`; edge ratio 0.68 shows what it saves |
| Shaped aperture would break every BSDF | Tests stay green while `Pdf`/`Sample` disagree | `SampleUnitDisk` serves both the lens and Malley's method | The lens got its own sampler (`aperture.h`), 25 Sep |

#### The rack focus — the criterion, measured

`assets/scenes/thin_lens.lua` renders three spheres at three depths from one
eye — through a pinhole, focused near, focused far — at a matched 256
rays/pixel so blur is the only variable. Mean gradient magnitude in a ±4 px
ring on each sphere's silhouette:

    shot                near ball   mid ball   far ball
    pinhole                  8.70       8.08      17.13
    near  (focus 2.05)       8.59       4.88       6.54
    far   (focus 7.01)       2.78       3.76      17.22

`docs/images/depth-of-field/step5-rack-focus-pinhole.png`, `-near.png`, `-far.png`.

**Why compare with the pinhole:** an in-focus edge is exactly as sharp as a
pinhole edge — the aperture can only cost sharpness away from the focal plane.
That is the invariant to check first if this ever regresses.

#### Issues in detail

**The camera basis was mirrored and the pixel grid was off by half a pixel.**
Found while writing the lens, because the lens is the first code to consume
`u_vec`/`v_vec` as directions rather than as step vectors.
`u = cross(up, view)` is screen *left* and `v = cross(u, w)` is screen *down*;
`RenderBand` cancelled both by stepping `(w - x)` and `+y` from a top-right
corner, so the image came out upright and the mirroring stayed invisible. The
basis is now `u = cross(w, up)` (right) and `v = cross(u, w)` (up), with the
orientation signs written at the point of use: `+(x + 0.5)*u` and
`-(y + 0.5)*v` from a top-left corner.

The half-pixel was the real bug. Stepping by `x` and `y` with no `+0.5`
samples pixel *corners*, so the frame sat half a pixel off in both axes and
the sample window overhung the top-left edge. **Measured on a scene built
mirror-symmetric about both screen axes**, where correct registration must
render symmetrically:

    spp     L-R asymmetry      T-B asymmetry
    400     0.622  before      0.623  before
    400     0.219  after       0.217  after
    6400    0.592  before      0.593  before
    6400    0.054  after       0.053  after

**Why two sample counts:** they separate bias from noise. 16× the samples
barely moves the old numbers — a systematic bias does not average away — while
the new ones fall by almost exactly 4× (= 1/sqrt(16)), which is Monte Carlo
noise converging to zero. Also fixed in the same pass: `d_float` computed
`h / 2` in `size_t`, truncating for odd heights (225 to 112).

**The focal plane is a plane because of a dot product.** `focus_t` divides by
`dot(pin_dir, w_vec)`, the axial component, not by `length(pin_dir)`. Dividing
by the length places each focal point a fixed distance along *its own ray*, so
the locus is a sphere around the eye rather than a plane.

**Measured, because a centred rack focus cannot see it:** seven identical
spheres, all at the same axial distance, spread across the frame at 800x450
and 40° fov, aperture 0.70, focused on exactly their distance. A flat focal
surface puts every one of them in focus; a curved one cannot. Silhouette
sharpness, and the ratio between the two builds:

    sphere      x=-5.4  x=-3.6  x=-1.8  x=0.0  x=+1.8  x=+3.6  x=+5.4
    dot (flat)   19.24   25.86   27.10  26.90   27.12   25.84   19.25
    length       13.16   23.35   26.93  26.88   26.89   23.31   13.29
    ratio         0.68    0.90    0.99   1.00    0.99    0.90    0.69

`docs/images/depth-of-field/step5-focal-plane-flat.png` and `-curved.png`. The ratio row is
the statistic that matters — the absolute numbers fall off at the edges in
*both* builds, because an off-axis sphere projects to an ellipse and the
measurement ring is a circle. The centre is **1.00**: the two divisors agree
exactly on axis, which is why a rack focus on a centred subject cannot detect
this error at all. It only shows up off-axis, where nobody is looking.

The curved build was produced by editing the one divisor, rendering, and
reverting — the same technique as the half-pixel measurement, and worth
repeating whenever a bug is invisible in the shipped build.

**`SampleUnitDisk` had two consumers, and that was a trap.** Step 3 made it
the body of cosine-weighted hemisphere sampling as well, via Malley's method —
a uniform disk sample lifted to the hemisphere is cosine-distributed, which is
why one function served the aperture and the BSDF. So a *shaped* aperture
(hexagonal bokeh, a bladed iris) is correct for the lens and would silently
break every BSDF's `Pdf`/`Sample` agreement, because the pdf still assumes a
uniform disk. **Neither the furnace nor `pdf mass == frac above horizon` catches
it** — measured 22 Sep by swapping a hexagon into `SampleUnitDisk`. All 10
render tests passed, and the pdf-mass pair stayed at 1 because `Pdf()` never
changed. The moment checks catch it: mean cosine 0.7437 against 2/3, and the
`cos²` integral in both the Lambertian and Blinn-Phong suites. So does
`lambertian: two constructions of the cosine lobe agree`, whose reference draws
from `SampleUnitBall` and cannot move with the aperture.

*Fixed 25 Sep, in that order:* `src/render/aperture.h` carries the shaped
cut-outs and `ThinLensRay` draws from it, leaving `SampleUnitDisk` to Malley.
The disk case still forwards to `SampleUnitDisk`, and the disk frame of
`bokeh.lua` came out byte-identical across the split.

#### Design notes

**`samples` and `lens_samples` are one budget, not two.** `total_samples` is
their product and nothing downstream sees the factors, because `RenderBand` is
a single flat loop: each iteration jitters the pixel *and* draws one aperture
point, so every ray is both an AA sample and a lens sample. 16x16, 256x1 and
1x256 render **byte-identical**. That is the correct Monte Carlo structure —
256 independent samples of a 4-D space — but the API implies a decomposition
the renderer does not have. `lens_samples` is a cosmetic multiplier today;
stratifying both domains is what would make it real (§7 backlog).

Two sharp edges left in place: `Enabled()` gates on `samples > 0`, so
`lens_samples = 0` silently yields a pinhole rather than an error; and the lens
multiplier only applies when `aperture_radius > 0`, which is what lets
`thin_lens.lua` pass `lens_samples = 16` on its pinhole shot without tracing
4096 rays.

**The lens is an angle, not a radius.** `defocus_angle` is the full apex angle
of the cone from a point on the plane of focus back to the rim of the lens,
which is scale-free where a radius in world units is not: 0.25 means something
different in a scene measured in metres and one measured in hundreds. The cost
is that holding a *radius* fixed across a focus pull — which is what a real
lens does — needs a different angle at each focus distance.

**What the model assumes, and therefore cannot do.** A thin lens has area but
no thickness, no glass and no aberration:

- **The disk is sampled uniformly**, so the bokeh is a uniform disc. Real
  optics vignette — the aperture a corner pixel sees is a lens-shaped sliver,
  not a circle — and there is no `cos^4` falloff here either. Both would be
  additions to `ThinLensRay`, not corrections to it.
- **Nothing is chromatic.** One focal point serves all three channels, so there
  is no longitudinal or lateral colour fringing at any aperture.
- **The ray direction stays unnormalized, and its length now depends on the
  camera.** A pinhole ray has `|dir| = d_float` (about 420 at 400x225, 30°
  fov); a lens ray has `|dir| = focus_distance` (about 4 in the same scene).
  Since `kEpsilon` and `kMaxT` are expressed in units of `|dir|`, turning the
  lens on shifts the effective near clip by ~100x. It is harmless today —
  `kMaxT` is `FLT_MAX` and the epsilon stays sub-micron on a primary ray that
  starts in empty space — but **step 8's slab test must not normalize**, and
  any future epsilon tuning has to hold for both cases.

**Known artifact, not a bug.** The far shot's out-of-focus near sphere is
visibly blotchy. Its circle of confusion is ~36 px, so a single pixel's rays
genuinely disagree — some hit the sphere, some miss it entirely — and variance
in an estimated mean is what noise is. An in-focus pixel's rays all strike
nearly the same point and agree. Same 256-ray budget, a far harder integral.

---

### Step 8 — BVH

| | |
|---|---|
| **Goal** | Median split, then SAH, flattened to a linear array. Traversal written **twice — recursive, then iterative — both kept**, selectable at run time, so their difference is measured instead of asserted |
| **Done when** | You can state rays/sec before and after on the same scene, recursive against iterative on the same binary, and explain where the remaining time goes. Part 4 of the series is built from this data |
| **Status** | ✅ **Done 9 October.** Rungs A–C, ordering and SAH done; the last same-day linear rows (`cornell_box`, `rtiow_final`) taken and the recursive/iterative result explained from a profiler. Moved to the part-4 write-up: heatmaps and the figure script. After the deadline: the rung D improvements |
| **Headline** | `macho-cows` (1 spp, one binary, 6 Oct): linear **4,725 ms** → recursive **24.7 ms**, iterative **23.2 ms**, **204×**. `cornell_box` (1 spp, one binary, 9 Oct): **23.4 s** → **76.8 ms**, **304×**. SAH 20% faster than median there. Recursive and iterative: **no measurable difference** with culling on, and the profiler says why: the walk is about 34% of the frame either way. *Re-run 13 November on the Cornell box with three vehicles:* the tree **323×** per sample, SAH 1.06×, and iterative ~9% faster with the median split in 5 of 5 rounds, no difference with SAH |

**Sections of this step:** [the ladder](#the-ladder-progress) (progress) ·
[before-numbers](#the-before-numbers) · [instruments](#the-instruments-and-why-each-exists) ·
[results](#results) · [where the time goes](#where-the-time-goes) ·
[issues and fixes](#issues-and-fixes) · [design decisions](#design-decisions) ·
[after step 9](#after-step-9-rung-d-improvements)

#### The ladder (progress)

Ordering that makes it debuggable — do **not** skip the gates. Every rung that
changes speed gets a bench run and rows in `docs/data/step8-bvh.csv`, and that
list of rows is part 4's outline. Verify with `BVH_VERIFY=1` throughout: a BVH
that is merely slow still renders correctly; one that drops triangles makes
holes that are easy to miss by eye.

**A. Instruments** — on the linear path, before any tree.

- [x] `BVH_TRAVERSAL` switch, logged in frame totals
- [x] Traversal counts in locals, flushed per thread when its band ends — one
      add per call measured 6× slower ([issues](#issues-and-fixes))
- [x] Ray counters by kind
- [x] Build-stats line, `bench` record, `scripts/bench_bvh.sh`, `docs/data/`.
      Done 5 October; the CSV has rows from committed build `73f524d`.
- [x] **Gate:** `linear` on the new binary reproduces the 22 September
      triangle-test counts exactly — `macho-cows` 3,264,652,910, `rtiow_final`
      3,461,967,608. The counts are deterministic, so any other figure means
      the plumbing changed the linear path. **Passed 6 October** on the
      working-tree build (`RT_STATS=1`, 1 spp): both counts to the digit.
      `macho-cows` was also exact in every checkpoint run on 5 October.

**B. Recursive.**

- [x] `Build()` with a **median split** on centroid bounds, longest axis,
      through a recursive helper. It splits by count, half to each side, so
      coincident centroids cannot stall it — every level shrinks. Uses
      `std::nth_element` since `cf6998d` (6 October); `std::sort` before.
      *Prediction, written before any timing: median build time falls by a
      third to a half. Each level costs O(n) instead of O(n log n), but the
      bounds pass over every level stays, and the sort often got input already
      sorted by its parent along the same axis. Render time unchanged: each
      half holds the same faces unless centroids tie at the median, so counts
      should match to the digit, except perhaps on box meshes, whose centroids
      tie.* **Result:** build time fell 54–56% (a little more than predicted);
      render time unchanged within noise; but counts moved on five of six
      scenes, because centroid ties are common on every kind of mesh, not just
      boxes ([results](#results)).
- [x] `TraverseRecursive()`, **tightening `t_best` on every accepted hit** —
      where most of the speedup comes from. Done 5 October, written after the
      iterative one; it visits the near child first to match it, and shares
      the leaf test and the near-child choice with it.
- [x] **Checkpoint**, with `AABB::Hit()` returning `true`: every triangle is
      tested once per traversal, so the tree's triangle count must equal
      `linear`'s **to the digit** and `BVH_VERIFY` must stay silent. This
      proves the tree holds every triangle exactly once before culling exists
      to hide a bug. **Counts passed** on both scenes, both traversals. **The
      time criterion ("roughly unchanged") failed** — the unculled tree is
      1.6–1.9× slower; explained in [issues](#issues-and-fixes).
- [x] `AABB::Hit()` slab test with a precomputed `1/dir`, and **no**
      normalisation: the rest of the renderer carries unnormalized directions
      and `t` must mean the same thing everywhere. Both traversals compute
      `1 / ray.GetDirection()` once per call.
- [x] Bench `linear` against `recursive` — the headline speedup. CSV rows
      for `macho-cows`, `hier`, `instance` and `nonhier2`, re-taken 6 October
      at `8dbfffa` and `cf6998d` with the tree runs, 30 rounds; **`cornell_box`
      and `rtiow_final` added 9 October** ([results](#results)): 304× and
      7.9×. `rtiow_final` was timed by hand, because linear and the tree
      write different images there — about 20 box grazes a frame, which the
      old code shows too. The heatmaps move to the part-4 write-up: they
      illustrate the result, they do not establish it.

**C. Iterative.**

- [x] At build time, check that `max_depth_` fits the traversal stack (64
      entries) and fail loudly if it does not
- [x] `TraverseIterative()`: an explicit fixed-size stack, near child first in
      both variants (originally "push right, then left")
- [x] **Gate:** node and triangle counts equal `recursive`'s to the digit, and
      the images hash identically, on every scene. **Passed 5 October** on
      `macho-cows`, `hier`, `instance`, `nonhier2` and `cornell_box` over 30
      rounds, `rtiow_final` over 5: one count and one hash per scene across all
      runs of both modes. `BVH_VERIFY` silent in 5 of 5 `recursive` runs of
      `macho-cows`. `final_animation` not run.
- [x] Prediction written down, then `recursive` against `iterative`,
      interleaved ([results](#results))
- [x] Explain the result from a profiler on both, not a guess. A small gap is
      a finding too: say why. From the disassembly: GCC keeps only half the
      recursion — the near-child call is a real `call`, and the far-child
      call, in tail position, became a jump back to the top of `VisitNode`.
      So it is one call per interior node, at a depth of about 11–13, which
      the return-address predictor handles well. **From the profiler, 9
      October:** the walk is the same share of the frame either way, 33–35%
      recursive against 34–36% iterative on `cornell_box`, inside the
      run-to-run spread ([where the time goes](#where-the-time-goes)). The
      time goes to the work at each node — the inlined slab test — not to
      how the next node is reached, so replacing the call with a stack push
      has nothing to save.

**D. Improvements**, each applied to both variants, each its own bench row.

- [x] **Front-to-back child ordering.** Each interior node stores its split
      axis, and the child on the ray's side of that axis is visited first.
      `macho-cows` nodes 4,193,917 → 4,069,473 (−3.0%), triangles 551,481 →
      493,144 (−10.6%), `BVH_VERIFY` silent; the rung C gate confirms the
      variants still agree.
- [x] **SAH split**, binned, 16 bins per axis. Triangle tests per ray fall
      32–53% on every scene ([results](#results)).
- [ ] The post-step-9 items: [children at the parent, a 32-byte node,
      leaf-ordered triangles, a wide BVH](#after-step-9-rung-d-improvements)

**Scope against the 10th.** A to C, plus ordering and SAH, are the step. The
optional items at the end of rung D are the first to cut.

**E. Trim the benchmark — done 6 October, before step 9.** The 6 October runs
took ~10 minutes for `cornell_box` alone (30 rounds × 4 configurations, then 30
counting rounds) and ~20 for `rtiow_final`, mostly re-measuring settled
questions. **Result: the same comparison — both scenes, median and SAH — now
runs in 63 s** and reaches the same conclusions (SAH 21% faster on
`cornell_box`, no difference on `rtiow_final`).

- [x] **Build time from every timed run; counts from two runs.** The first
      plan was to count once. It would have lost `build_ms`'s spread, which
      was only recorded in counting runs and was how `nth_element` was
      measured (−55% median build). So build timing became always-on — two
      clock reads per mesh at load — and every timed run records its own.
      Counts come from two `RT_STATS=1` runs per configuration: one to get
      them, one to check determinism (a destructor-based flush once gave
      wrong totals in 18 of 30 runs).
- [x] **Time `iterative` only by default.** Recursive against iterative is
      settled: three separate runs, within ~1–2%, inside noise. `recursive` is
      gated instead: one counting run per scene and split must match
      `iterative`'s image and counts to the digit.
- [x] **`linear` only on request** (`-m linear`). It is ~190× slower, and its
      before-numbers are recorded.
- [x] **`RT_SPP` and `-p`**, so slow scenes bench at a few spp: ms per
      pixel-sample is linear in spp (2.009× for 2×), and the fixed per-frame
      cost is down to ~2 ms.
- [x] **5 rotated rounds by default, and the median beside the mean.** The
      laptop throttles (see §6), and the median shrugs off the outliers.
- [x] **`ctest` times.** Serial 15.8 s; slowest are the BVH-vs-linear checks
      on the Lamborghini (2.5 s) and spaceship (1.9 s) meshes and the
      resolution test (1.8 s), all real coverage, so nothing is dropped.
      **Run it in parallel instead:** `ctest -j 8` takes 3.5 s. The documented
      commands now say so.

All gates held: default renders hash-identical to `HEAD` on `simple`,
`macho-cows`, `hier` and `nonhier2`; 40 of 40 tests; style clean.

#### The before-numbers

**Why they had to be taken first:** once the tree exists, the slow path can
only be measured with instruments that were in place before it. Taken **22
September 2026, this machine, on the guarded build** — the specular shadow-ray
guard ([issues](#issues-and-fixes)) is part of the baseline, so that the tree
is measured against it rather than credited with it.

**Do not compare against the 13 September figure of 3490 ms** (§6): the same
uninstrumented binary measured ~3960 ms on the 22nd, so the machine, not the
code, moved by about 7%. A comparison is only valid against numbers taken on
the same day as the after-numbers, or re-taken alongside them.

| Scene | Res | spp | pixel-samples | Triangles | Render | Triangle tests |
|---|---|---|---|---|---|---|
| `simple.lua` (5 spheres, no mesh) | 256x256 | 1 | 65,536 | 0 | 17 ms | 0 |
| `macho-cows.lua` | 256x256 | 1 | 65,536 | 17,530 | **4067 ms** | **3,264,652,910** |
| `rtiow_final.lua` (balls and boxes) | 480x270 | 1 | 129,600 | 9,064 | **6087 ms** | **3,461,967,608** |
| `cornell_box.lua` (car, drone, ship) | 400x400 | 32 | 5,120,000 | 21,084 | **940,119 ms** | **685,905,974,124** |

Means of three: `simple` 18/17/17, `macho-cows` 3896/4058/4248, `rtiow_final`
6064/5970/6228. The Cornell box is a single run, at 15m40s. `rtiow_final`'s
row is at 1 spp: its scene file defaults to `SAMPLES = 8` × `LENS_SAMPLES = 4`,
so reproduce it from a copy with both set to 1.

One row is dropped rather than re-taken: `keyblade.obj` was a probe with no
scene file behind it (256x256, 1 spp, 43,354 triangles, 17,062 ms,
15,917,334,392 tests). It is not reproducible from the repository, so it is not
a baseline.

**The derived quantities — why they exist:** wall-clock alone cannot separate
"the tree is working" from "the machine was busy"; these can.

| Scene | tests / pixel-sample | scans / pixel-sample | M tests/s | ms / pixel-sample |
|---|---|---|---|---|
| `macho-cows` | 49,815 | 2.84 | 803 | 0.0621 |
| `rtiow_final` | 26,713 | 2.95 | 569 | 0.0470 |
| `cornell_box` | 133,966 | **6.35** | 730 | 0.1836 |

- **tests / pixel-sample** = triangle tests / (width x height x spp). Divide
  that by the scene's triangle count and you get
- **scans / pixel-sample**: how many times an average pixel-sample scans a
  whole mesh. It is the ray count per sample in disguise — one primary ray,
  plus a shadow ray per hit, plus bounces to the depth cap. `macho-cows` at
  2.84 is a scene whose rays escape to the sky quickly; `cornell_box` at
  **6.35** is one where they cannot, because the room is closed. That 2.2x is
  the whole reason to keep a closed scene in the set.
- **M tests/s** is the machine's throughput, and it is **not constant**: it
  runs 569 to 803 across these three, because bigger frames and bigger meshes
  fall out of cache. Extrapolating a time from *another* scene's rate is worth
  about 30 per cent; extrapolating within one scene is good to about 1 per
  cent.
- **ms / pixel-sample** is the figure to scale a render time by. Doubling spp
  doubles it, and that held on the pre-guard build: the Cornell box took
  532,435 ms at 16 spp and 1,069,428 ms at 32, a factor of 2.009.

**Why these scenes, and why both comparison scenes stay.** `rtiow_final` and
`cornell_box` are deliberately opposite, and the tree should move them by
different amounts:

- `rtiow_final` is **open**, and most of its primitive count is 238 separate
  12-triangle box meshes. A per-`Mesh` tree gives each of those its own
  trivial tree and does nothing for the linear walk over 460-odd scene nodes.
  Expect a modest gain, dominated by the ship's 6,208 triangles.
- `cornell_box` is **closed**, and its 21,084 triangles sit in three meshes a
  ray bounces between until `max_depth` stops it. Almost all of the cost is
  inside meshes, which is exactly what the tree indexes. Expect the large gain
  here.

Per pixel-sample the Cornell box costs **3.9x** what `rtiow_final` does
(0.1836 ms against 0.0470). That ratio, not the raw wall-clock, is the honest
comparison — the two run at different resolutions and sample counts.
`assets/scenes/macho-cows.lua` remains the primary comparison scene: it is the
one with a published history.

Reproduce any row with:

```bash
RT_STATS=1 RT_LOG=info,geom:debug BVH_TRAVERSAL=linear ./build/raytracer assets/scenes/macho-cows.lua
```

Quality renders, kept as the visual before-state:
`docs/images/bvh/step8-baseline-rtiow.png` (480x270, 192 spp, **21m31s**
unguarded) and `docs/images/bvh/step8-baseline-cornell.png` (400x400, 32 spp,
**17m49s** unguarded, **15m40s** guarded). Neither was re-rendered, because
neither changed: the guarded build reproduces both bit for bit. Both make the
case for this step from opposite directions: the first has 6,208 ship
triangles with no bounding-volume early-out, so every ray that reaches the sky
pays for all of them; the second has no sky to reach.

#### The instruments, and why each exists

| Instrument | Why it exists | State |
|---|---|---|
| `BVH_TRAVERSAL=linear\|recursive\|iterative` | The machine drifts ~7% between days, so the before-number is re-taken alongside every after-number — inside one binary, so builds are not also being compared | Done; unset means `iterative` since 5 Oct |
| Triangle counter on the linear path | Without it the linear scan read 0 tests, and the data half of the comparison did not exist | Done 22 Sep |
| Node and triangle counters in the tree | Deterministic counts see changes wall-clock cannot | Done; per-thread tallies |
| `RT_STATS=1` | Counting cost 17–20%; timed runs must not pay it | Done; opt-in |
| Ray counts by kind | The exit criterion asks for rays/sec, and traversal calls are not rays | Done |
| Build-stats line | Build time falls outside `done in N ms`; without this line it is reported nowhere | Done |
| `bench` record + `scripts/bench_bvh.sh` | One grep-able line per run; interleaved, rotated, hash-checked rounds | Done |
| `BVH_HEATMAP=<path>.png` | Shows *where* the tree spends its work | To do |
| `scripts/bvh_figure.py` | Regenerates the post's charts from the CSV | To do |

**One binary, three paths.** `BVH_TRAVERSAL` is read once, like `BVH_VERIFY`.
`linear` forces `LinearScan` even when the tree is built. The mode is logged in
the frame-totals line, so no log is ambiguous about which path produced it. The
bench script always sets it explicitly. Before the default switched to
`iterative` on 5 October, `linear` and `iterative` wrote byte-identical images
on `macho-cows`, `hier`, `instance` and `nonhier2`, 3 rounds each.

**Counters that do not perturb what they count.** One `fetch_add` per node
visited, from 20 threads onto one cache line, would cost about as much as the
box test being counted. The plan was to count into locals and add once per
traversal; that turned out not to be enough either — see the counter entries in
[issues](#issues-and-fixes). **Decision (5 October): counting is opt-in.**
`RT_STATS=1`, read once before `main` (`src/core/stats.h`), turns on every
render-path counter. With it off, no counter touches `thread_local` or shared
state, and the frame-totals line says `counts off` instead of printing zeros.
Timed runs leave it off; counts come from a separate run with it on — they are
deterministic, so one counting run per configuration is enough. One binary,
interleaved, flag off vs on: `macho-cows` 41.8 vs 47.8 ms (30 rounds),
`cornell_box` 2534 vs 3183 ms (10 rounds). Counts with it on were identical in
every run.

**Ray counts.** Each band counts into its own struct, with no thread-local
access, and adds it to the frame totals once. `RT_LOG=render:debug` prints
`rays: primary, shadow, bounce, total`, and the BVH frame totals gained `calls`
(mesh queries, in every mode). Primary rays equal width x height x spp exactly:
65,536 on `macho-cows`, 5,120,000 on `cornell_box`. Rays and calls are
identical in linear, recursive and iterative, and identical across 30 runs.
`macho-cows` makes 184,715 rays and 3,140,155 mesh queries, 17 per ray: plane,
buckyball, three cows and twelve boxes. Divide by rays, not calls, for
nodes-per-ray and tests-per-ray.

**Build stats**, one line per mesh at load, on the existing `geom` debug line
for OBJ meshes (the 12-triangle `NonhierBox` meshes do not log): build ms, node
count, leaf count, max depth, mean and max triangles per leaf. `cow.obj`: 5804
faces, 4095 nodes, 2048 leaves, depth 11, 2.83 triangles per leaf (max 3),
built in 2.46 ms (sd 0.07, 30 runs), against a ~45 ms render. Leaves equal
(nodes + 1) / 2 on all nine meshes, as a tree where every interior node has two
children requires. `Build()` also logs an error if the leaves' face total
differs from the mesh's; that check always runs. Timing and stats are behind
`RT_STATS=1`.

**One machine-readable line per run.** A single `bench` record with everything
a row needs: date, commit, scene, resolution, spp, threads, traversal mode,
split, leaf size, build ms, render ms, rays by kind, nodes visited, triangles
tested. **`scripts/bench_bvh.sh`** runs the matrix and appends to
`docs/data/step8-bvh.csv` — under `docs/` because `renders/` is ignored and the
data has to survive until the post. Its rules, each there because breaking it
once produced a wrong number:

- **Interleaved, not blocked,** and **rotated** each round, so drift lands on
  every configuration equally.
- **Hashes checked every run:** within one split, every mode must write a
  byte-identical image. A mismatch aborts the run.
- **Times and counts from separate runs:** timed runs leave `RT_STATS` off and
  each records its own `build_ms` — build timing is always on since rung E,
  so build time keeps a per-round spread. Counts come from **two**
  `RT_STATS=1` runs per configuration: one to get them, one to check they are
  deterministic. *(For the 6 October rows, `8dbfffa` and `cf6998d`: one
  counting run per configuration per round, which is where `build_ms` came
  from then. The script at `cf6998d` has that version.)*
- **Recursive is gated, not timed,** unless `-m` asks for it: one counting run
  per scene and split must match `iterative`'s image and counts to the digit.
- **Slow scenes run at a few spp** with `-p` (`RT_SPP`): ms / pixel-sample is
  linear in spp (2.009x for 2x), so a low-spp run compares configurations as
  well as a full one. This replaces the old 200x200 Cornell probe.

**`scripts/bvh_summary.py`** turns the CSV into every table in
[results](#results); its docstring defines each figure (sample sd, Mrays/s,
per-ray counts, the paired ratio, the drift control).

**Still to build:**

- **The heatmap.** `BVH_HEATMAP=<path>.png`: for each pixel, the nodes visited
  by its primary rays, false-coloured on a log scale, with a second image for
  triangle tests. Read the thread's local counters before and after the
  primary ray and take the difference. Use **one fixed colour scale** across
  every mode and scene, and state its range in the caption: heatmaps each
  normalised to their own maximum all look alike, whatever they show. The
  linear scan's triangle-test heatmap is the control — flat, with every pixel
  paying for every triangle. (`RT_VIEW` in `src/render/debug_view.h` is the
  natural home for it.)
- **The figure script.** `scripts/bvh_figure.py` reads the CSV and draws the
  post's charts, the way `scripts/malley_figure.cc` regenerates the Malley
  post's figure. Two charts: render ms per scene per mode, with the spread;
  and tests-per-ray per mode on a log axis, since the linear scan sits in the
  tens of thousands and the tree should not.
- **Capture the broken one.** The first `BVH_VERIFY` mismatch drops triangles
  and leaves holes. Render the frame before fixing it (see the publishing plan
  in `ENGINEERING.md`).

#### Results

Every table here comes from `docs/data/step8-bvh.csv` through
`scripts/bvh_summary.py`; the command is given with each. Times are ms, mean
(sample sd), counting off, 20 threads.

**Linear against the tree** — the headline. `bvh_summary.py --commit
8dbfffa`: 6 October, 1 spp, median split, one binary, 30 interleaved and
rotated rounds per configuration. Speedup is the geometric mean of the
per-round linear ÷ iterative ratios; the tree was faster in 30 of 30 rounds on
every scene.

| Scene | linear | recursive | iterative | rays/s, linear → iterative | speedup |
|---|---|---|---|---|---|
| `macho-cows` | 4,725 (504) | 24.7 (5.4) | 23.2 (3.3) | 39.1 k → 7.96 M | **204×** |
| `nonhier2` | 80.5 (6.9) | 33.3 (4.0) | 32.6 (4.9) | 8.67 M → 21.4 M | 2.49× |
| `instance` | 38.5 (5.0) | 18.4 (3.3) | 18.7 (4.4) | 4.65 M → 9.58 M | 2.09× |
| `hier` | 22.0 (4.5) | 12.9 (3.3) | 12.2 (2.2) | 10.7 M → 19.4 M | 1.80× |

The 5 October rows (`73f524d`, 20 rounds) gave 138×, 2.2×, 1.7× and 1.5×.
Those included the ~11 ms background decode inside the timer, fixed since
([where the time goes](#where-the-time-goes)). A fixed cost added to both
sides shrinks every ratio, `macho-cows` most: (4,725 + 11) ÷ (23.2 + 11) is
138.

The gap between `macho-cows` and the rest is the per-mesh design showing: the
others are scene-graph-bound, with little inside their meshes for a tree to
skip. Triangle work on `macho-cows`, same day, same binary (~46 ms tree against
~3660 ms linear):

| mode | nodes visited | triangles tested |
|---|---|---|
| linear | 0 | 3,264,652,910 |
| iterative, left then right | 4,193,917 | 551,481 |
| iterative, near child first | 4,069,473 | 493,144 |

**The two slow scenes, 9 October** (`a6c1350-dirty`: the textures work,
uncommitted at the time). 1 spp, median split, 5 rounds, order alternated by
round. Speedup is the geometric mean of the per-round linear ÷ iterative
ratios; the tree was faster in every round.

| Scene | linear | iterative | triangle tests, linear → tree | speedup |
|---|---|---|---|---|
| `cornell_box` | 23,410 (1,535) | 76.8 (1.6) | 21,084 → 8.49 per ray | **304×** |
| `rtiow_final` | 4,435 (190) | 561 (32) | 3,243,570,528 → 1,190,672 per frame | **7.9×** |

`cornell_box` is `bvh_summary.py --commit a6c1350-dirty`: the bench script,
images identical across the modes, recursive matching iterative to the digit.
It rises to 13.3 Mrays/s from 0.043. The 22 September before-number, 940 s,
was the full 32 spp frame; this is one sample of it, in one binary with the
tree.

`rtiow_final` was timed by hand (`docs/data/step8-rtiow-linear-vs-iterative.csv`),
because `bench_bvh.sh` stops when two modes write different images, and here
they do: `BVH_VERIFY` reports about 20 mesh queries a frame where the linear
scan hits a box and the tree does not. All are on 12-face meshes — the boxes
— and fall in two groups: hits at t ≈ 1.5e-5, a bounce ray meeting its own
surface, and grazes at t ≈ 0.07–2. The binary from before step 9 (`50b12c6`)
reports 19 of the same kinds, so this is not from the textures work. Each
changed hit then knocks that band's random numbers out of step for the rest
of the frame, which is how 20 queries become 2,266 differing pixels. It is in
the [backlog](#7-off-staircase-backlog).

Why 304× on one and 7.9× on the other: triangle tests fall by 2,500–2,700×
on both, but `rtiow_final` queries 239 meshes per ray through the scene graph
([where the time goes](#where-the-time-goes)), and the tree does nothing for
that. Once the spaceship stops costing 3.2 billion triangle tests, its frame
is mostly graph.

**Recursive against iterative.** *Prediction, 5 October, before any timing:
iterative is faster, because its explicit stack replaces the call frame
recursion pushes for every node visited. No magnitude given.* **Result: no
measurable difference with culling on.** ms, mean (sd), 30 rounds unless noted:

| Scene | recursive | iterative |
|---|---|---|
| `macho-cows` | 52.1 (5.2) | 51.0 (4.9) |
| `hier` | 24.9 (1.6) | 24.5 (1.6) |
| `instance` | 40.9 (2.8) | 42.5 (4.7) |
| `nonhier2` | 46.7 (2.4) | 47.6 (3.4) |
| `cornell_box` | 3837 (433) | 3798 (493) |
| `rtiow_final` (5 rounds) | 46,536 (1302) | 46,551 (2887) |

Iterative is ahead on three scenes and behind on three. With culling off on
`macho-cows`, where the walk dominates (30 rounds): recursive 9422 ms (950),
iterative 9269 ms (896); the paired difference is +153 ms (sd 1030), and
recursive was slower in 20 of 30 rounds. At most a ~1–2% edge for iterative,
not separable from noise. The prediction's direction may hold; its size is
lost in noise wherever culling is on. The disassembly explains why (rung C).

Re-run 6 October inside the SAH bench (`bvh_summary.py --commit 8dbfffa`, 30
rounds, rotated). Iterative ÷ recursive, geometric mean of the per-round
ratios, with the rounds iterative won:

| Scene | median split | SAH split |
|---|---|---|
| `macho-cows` | 0.950 (18/30) | 1.004 (14/30) |
| `hier` | 0.960 (15/30) | 0.968 (17/30) |
| `instance` | 1.004 (12/30) | 0.911 (22/30) |
| `nonhier2` | 0.974 (17/30) | 1.002 (17/30) |
| `cornell_box` | 0.988 (21/30) | 0.972 (25/30) |
| `rtiow_final` (5 rounds) | 1.044 (1/5) | 1.049 (1/5) |

Same verdict. Within 5% either way except `instance` under SAH (0.911), and
no sign that holds across scenes:
`cornell_box`, the scene where traversal dominates, leans iterative by 1–3%,
while `rtiow_final` leans recursive over only 5 rounds.

**Re-run 13 November on the two Cornell boxes** (`rung4b`, 20 threads,
5 rounds, part 4's re-run; same ratio, iterative ÷ recursive, rounds
iterative won):

| Scene | median split | SAH split |
|---|---|---|
| `cornell_vehicles` (16 spp) | **0.917** (0.89–0.94), 5/5 | 1.016 (0.97–1.10), 3/5 |
| `cornell_blocks` (64 spp, no meshes) | 0.990 (0.95–1.02), 2/5 | 1.018 (0.94–1.11), 3/5 |

The first result here that holds in every round: on the vehicles with the
median split, iterative is ~9% faster. Under SAH the difference is gone, and
the blocks, which have no meshes, give the noise floor. Not profiled.

**SAH against median.** Binned, 16 bins per axis; the cost is triangles ×
surface area per side, falling back to the median when every centroid
coincides. `BVH_SPLIT=median|sah` selects it at run time; median is still the
default. Trees are valid on all nine meshes, max depth 16.

`bvh_summary.py --commit 8dbfffa`: 6 October, median still split by a full
sort, iterative, 30 interleaved and rotated rounds (`rtiow_final` 5). Each
scene at its own resolution and spp (`cornell_box` 400x400, 32 spp). SAH ÷
median is the geometric mean of the per-round ratios.

| Scene | triangles/ray, median → SAH | nodes/ray | median | SAH | SAH ÷ median | SAH won |
|---|---|---|---|---|---|---|
| `cornell_box` | 8.505 → 4.461 (−47.5%) | 24.14 → 20.58 | 2,349 (304) | **1,887 (248)** | **0.803** | 29/30 |
| `hier` | 2.088 → 1.360 (−34.8%) | 6.46 → 5.62 | 12.20 (2.15) | 11.18 (2.09) | 0.916 | 22/30 |
| `instance` | 1.366 → 0.901 (−34.0%) | 13.40 → 13.53 | 18.66 (4.37) | 18.14 (4.79) | 0.968 | 21/30 |
| `nonhier2` | 0.599 → 0.277 (−53.8%) | 2.63 → 2.65 | 32.57 (4.88) | 32.19 (4.25) | 0.991 | 14/30 |
| `macho-cows` | 2.670 → 1.813 (−32.1%) | 22.03 → 21.22 | 23.20 (3.26) | 23.17 (3.28) | 0.998 | 16/30 |
| `rtiow_final` | 3.034 → 1.527 (−49.6%) | 242.49 → 242.44 | 23,069 (2,005) | 23,199 (1,632) | 1.007 | 2/5 |

`cornell_box` goes from 13.9 to 17.2 Mrays/s. Recursive gives the same
picture (`cornell_box` 0.816, SAH won 29/30; `hier` 0.908, 22/30).

**What this says.** SAH cuts triangle tests by a third to a half on every
scene, but the clock follows only where triangle tests are a large share of
the frame: `cornell_box` (−20%) and `hier` (−8%). Elsewhere the ratio is
within a few % of 1, with SAH winning about half the rounds. Those frames go
to the scene graph, not to triangles: `rtiow_final` asks 239 meshes per ray
and visits 242 nodes per ray under either split
([where the time goes](#where-the-time-goes)). SAH is never measurably
slower.

**SAH also builds faster than the sorted median.** Scene totals over 30
counting runs: `macho-cows` 2.26 ms (sd 0.13) against 2.58 (0.18);
`cornell_box` 8.42 (0.57) against 10.12 (1.07). Binning costs O(n) per level;
the sort cost O(n log n). On the cow SAH builds fewer nodes (3,665 against
4,095) but a deeper tree (15 against 11). This replaces the "7.2 ms against
4.4 ms" quoted here before, which the per-round build times do not
reproduce.

**Images.** SAH and median write the same image on five scenes. On
`cornell_box` they differ (`e637150c` against `e8fae1a6`); see the correction
below.

**Median by `nth_element` instead of a full sort (`cf6998d`).** The
prediction is in [rung B](#the-ladder-progress). `bvh_summary.py --before
8dbfffa --after cf6998d --control sah`. The two benches ran back to back on 6
October with the same matrix, each from its own git worktree, so no other
build could replace the binary mid-run ([issues](#issues-and-fixes)). They are
not interleaved, so they carry the drift between them: SAH, whose code did not
change, moved 0.85–1.06× between the runs. SAH is therefore the control, and
"÷ control" divides a median ratio by SAH's in the same scene and traversal.

Build time, the scene's meshes in total, ms, iterative rows, 30 counting runs
(`rtiow_final` 5):

| Scene | sort | `nth_element` | after ÷ before | ÷ control |
|---|---|---|---|---|
| `macho-cows` | 2.578 (0.183) | 1.141 (0.029) | 0.443 | 0.434 |
| `cornell_box` | 10.119 (1.072) | 4.511 (0.320) | 0.446 | 0.441 |
| `rtiow_final` | 2.999 (0.024) | 1.662 (0.250) | 0.554 | 0.571 |

The recursive rows build the same trees and agree (0.451, 0.456, 0.489). So
the median build is 54–56% faster, a little beyond the predicted third to a
half (45–51% on `rtiow_final`, 5 runs), and it now takes about half SAH's time
(`macho-cows` 1.14 against 2.30 ms, `cornell_box` 4.51 against 8.52). The
other three scenes' meshes build in under 0.03 ms, too short to compare.

**Render time: unchanged within noise.** ÷ control, iterative / recursive:
`cornell_box` 0.991 / 1.001, `macho-cows` 0.981 / 0.951, `nonhier2` 0.970 /
0.986, `hier` 1.034 / 1.009, `rtiow_final` 0.979 / 1.044. `instance`, whose
tree did not change at all, reads 0.984 / 1.058, so ±6% is this method's floor
on the small scenes. Without the control the raw ratios ran 0.87–1.10.

**Counts: the prediction was wrong.** They moved on five of six scenes
(median split; both traversals identical):

| Scene | nodes visited, sort → `nth_element` | triangles tested | image |
|---|---|---|---|
| `hier` | 1,527,558 → 1,576,984 (+3.2%) | 493,928 → 602,002 (+21.9%) | same |
| `nonhier2` | 1,836,334 → 1,846,320 (+0.5%) | 418,081 → 444,899 (+6.4%) | same |
| `rtiow_final` | 2,958,977,539 → 2,959,272,645 (+0.01%) | 37,018,412 → 37,789,694 (+2.1%) | same |
| `macho-cows` | 4,069,473 → 4,060,789 (−0.2%) | 493,144 → 493,441 (+0.06%) | same |
| `cornell_box` | 785,339,570 → 786,055,350 (+0.09%) | 276,695,380 → 276,625,493 (−0.03%) | changed, now SAH's |
| `instance` | 2,397,050, unchanged | 244,266, unchanged | same |

The cause is ties at the median, and it was tested rather than assumed. With
the comparator breaking ties by face index, `(centroid, face)`, `std::sort`
and `std::nth_element` gave identical node and triangle counts to the digit on
the five scenes tried (all but `rtiow_final`). Without a tie-break, which of
the faces sharing the median centroid go left is up to the algorithm, and
their boxes set how much the two halves overlap. The tie-broken counts are a
third set again (`hier`: 544,552 triangles), so `hier`'s +21.9% is tie order,
not a property of `nth_element`. Node, leaf and depth figures were identical
on every mesh; `BVH_VERIFY` was silent on all five scenes with the new tree,
including the full `cornell_box` frame; `bvh_test` passed with the same six
grazes.

**The `cornell_box` image, and a correction.** The new median tree renders
exactly SAH's image (`e637150c`), with SAH's ray counts (32,532,034 against
sort's 32,532,061), and `BVH_VERIFY` finds no mismatch in it. So the
difference between the median and SAH images was **not** the graze that
`BVH_VERIFY` flagged under SAH, as [issues](#issues-and-fixes) said: a tree
with no such mismatch changed the image the same way. `BVH_VERIFY` compares
hit and `t` (to 1e-4) per mesh query, not which triangle won, and a
disagreement on a mesh behind another object never reaches the image. The
difference is consistent with two triangles hit at the same `t`, or within
1e-4, with the tree deciding which one wins. That has not been confirmed ray
by ray.

#### Where the time goes

**Why profile:** the exit criterion asks to *explain* the remaining time, not
just shrink it. No sampling profiler is installed, and the Windows tools cannot
read MinGW symbols, so the profile came from a minimal sampler,
`scripts/sample_profile.cc` with `scripts/symbolize_profile.py`. It suspends
each render thread every few ms, reads its instruction pointer and maps it
through `nm`. Three runs agreed to within about half a percentage point, ~3,900
worker samples each.

Share of worker samples, after the two fixes the profile found
([issues](#issues-and-fixes)):

| | `macho-cows` 64 spp | `cornell_box` |
|---|---|---|
| `TraverseIterative` (box tests inlined) | 23% | 43% |
| `IsTriangleIntersection` | 3.5% | 14% |
| scene graph (`SceneNode`, `GeometryNode`, `ToLocal`/`ToWorld`) | 38% | 18% |
| `Mesh::IsHit` dispatch | 6% | 6% |
| spheres | 5% | 1% |
| shading, sampling, `pow` via `exp2l`/`log2l`, environment | ~12% | ~5% |
| system DLLs | 8.5% | 8.5% |

**`macho-cows` is a scene-graph benchmark more than a BVH one.** Each ray asks
17 meshes in turn, each query transforms the ray into the mesh's space, and 1.3
nodes are visited per query, so most queries end at the mesh's root box.
Nothing culls a whole subtree: there is no top-level structure over the
instances, which is the shared-BVH half of step 12. In `cornell_box`, traversal
and triangle tests dominate, as a BVH benchmark should.

**A fixed cost per frame, separated from the per-ray cost.** Fitting
`macho-cows` at 1, 2, 4, 8 and 16 spp (10 interleaved rounds each) gives
12.9 ms fixed + 19.1 ms per spp. So 42% of the 1 spp frame did not depend on
rays at all, and per-ray comparisons belong at 16 spp or more. The fixed cost
was the background texture decode — fixed, see [issues](#issues-and-fixes).

**Recursive against iterative, from the profiler (9 October).** Rung C left
one question: why do the two run within noise of each other? `cornell_box` at
32 spp, the scene where traversal dominates, two profiles per traversal,
3,300–4,100 worker samples each (`docs/data/step8-profile-cornell-*.txt`):

| Share of worker samples | recursive | iterative |
|---|---|---|
| the walk: `VisitNode` + `TraverseRecursive`, or `TraverseIterative` (slab test inlined) | 33.3%, 34.8% | 34.4%, 35.8% |
| `IsTriangleIntersection` | 14.9%, 13.9% | 13.3%, 14.0% |
| scene graph (`ToLocal`, `HitChildren`, `GeometryNode::IsHit`, `ToWorld`) | 16.6%, 16.8% | 16.9%, 17.3% |
| `Mesh::IsHit` dispatch | 4.6%, 4.3% | 4.9%, 4.9% |
| unattributed (`.text`: local code `nm` gives no name) | 7.4%, 7.9% | 8.0%, 7.2% |
| system DLLs | 11.2%, 10.3% | 11.9%, 10.4% |

The walk costs the same share either way, inside the 1.5-point spread between
two runs of the same binary. Its time is the work done at each node — two
child boxes, six slab planes each — and recursion adds only the call that
reaches the node, one per interior node, which GCC halved by turning the
far-child call into a jump. An explicit stack replaces that call with a push
and a pop, and saves nothing measurable. The way to speed the walk up is
less work per node — the 32-byte node and the wide BVH in
[after step 9](#after-step-9-rung-d-improvements) — not a different way of
reaching it.

The profiler's symbolizer had been printing `VisitNode` as a blank line: it
cut each name at its first `(`, and `nm` writes the function as
`(anonymous namespace)::VisitNode(...)`. Fixed in
`scripts/symbolize_profile.py` before these numbers were read.

#### Issues and fixes

| Date | Issue | Symptom | Cause | Fix | Result |
|---|---|---|---|---|---|
| 22 Sep | Shadow-ray far bound | `cornell_box` rendered black | Bound was `kMaxT`, but the unnormalized shadow ray puts the light at `t = 1` | Far bound `1.0` (step 10 note) | Existing scenes byte-identical |
| 22 Sep | NEE at specular hits | Wasted occlusion traversals | `Eval` is exactly 0 off the delta direction | Guard on `!IsSpecular()` | 9.0–11.3% fewer triangle tests, byte-identical |
| 22 Sep | Linear path counted 0 tests | No "before" data | Counter only in `Traverse` | `CountTrianglesTested()`, one add per scan | Free within noise |
| 5 Oct | Counting cost 5× the work | 225 ms vs 36 ms on `macho-cows` | One shared `fetch_add` per counter per call | Per-thread tallies | Still ~17–20% → made opt-in |
| 5 Oct | Destructor flush wrong | Totals short, or off by 2^32, in 18 of 30 runs | MinGW emulated TLS: unreliable thread-exit destructors | Explicit `FlushThreadStats()` | 30 of 30 exact |
| 5 Oct | Locks in the hot path | 18–22% of time in `pthread_*`, `__emutls_get_address` | `NonhierBox` ran `std::call_once` on every test | Build the box mesh in the constructor | 64 spp 1770 → 1242 ms |
| 5 Oct | Background decoded inside the timer | 12.9 ms fixed per frame | `Render` decoded the 3.3 MB PNG on every call | Decode once in `SetBackground` | 1 spp 31.8 → 20.9 ms |
| 5 Oct | Unculled tree slower than the scan | 1.6–1.9× slower, same triangle tests | Out-of-line triangle test, plus the walk itself | Explained, not fixed (culling makes it moot) | `-flto` closes ~45% |
| 5 Oct | Hit accepted at `t = NaN` | Any later triangle could "win" | Parallel ray; "outside the range" written as two comparisons lets NaN through | Checks accept only what is inside the range | No scene image changed |
| 5 Oct | One `BVH_VERIFY` mismatch under SAH | One mismatch in the full `cornell_box` frame | A graze 2 float steps outside a vertex; SAH's tighter leaf box rejects it | `tests/bvh_test.cc` classifies grazes | Not a bug in the tree. *Not* the cause of the 278-pixel median/SAH image difference, as first thought (6 Oct, [results](#results)) |
| 5 Oct | Bench order bias | Second-run config ~6% slow on 30 ms scenes; flipped `nonhier2`'s verdict | Fixed order within a round | Rotate the order every round | 5 Oct CSV rows may carry few-% bias |
| 6 Oct | Bench reported rows it never wrote | "appended 600 rows", CSV unchanged | The CSV was held open elsewhere ("Device or resource busy"); the append was unchecked and the exit trap deleted the rows | Check the append; on failure keep the rows in a temp file and exit non-zero | 600 rows re-taken |
| 6 Oct | A bench run died with no output | No `bench` record, `cornell_box` round 5 | Another session rebuilt `build/raytracer.exe` at that instant | Bench each commit from its own git worktree in `%TEMP%` | Not a renderer crash: 145 reruns, 0 failures |
| 6 Oct | Median counts moved with `nth_element` | `hier` +21.9% triangle tests | Ties at the median centroid, broken differently by `sort` and `nth_element` | None needed; a `(centroid, face)` tie-break makes the two identical | Build −54–56%, render unchanged |
| 9 Oct | Linear and tree images differ on `rtiow_final` | Bench aborts: "wrote a different image" | ~20 box hits a frame the linear scan accepts and the tree rejects, at the origin (t ≈ 1.5e-5) or grazing; present before step 9 too (19 in `50b12c6`) | Timed by hand; queued in the backlog | `cornell_box` unaffected: same image both ways |
| 9 Oct | Profile showed a blank top entry | `VisitNode`'s 29–30% printed with no name | `symbolize_profile.py` cut names at the first `(`, which in `(anonymous namespace)::` is the first character | Keep the namespace prefix, then cut | Recursive and iterative profiles comparable |

**The specular shadow-ray guard, and why it landed before the tree.** Next
event estimation ran at *every* hit, including hits on mirror, metal and
dielectric. Those materials answer `Eval` with exactly zero for every direction
but their one, and a point light is never on it — so each such hit bought a
full occlusion traversal and multiplied the result by zero. The NEE loop is now
guarded by `!material->IsSpecular()`. Both binaries were built and run
alternately, so any drift in the machine landed on both:

| Scene | Triangle tests, unguarded | guarded | Removed |
|---|---|---|---|
| `macho-cows` | 3,264,652,910 | 3,264,652,910 | **0%** |
| `rtiow_final` | 3,904,109,528 | 3,461,967,608 | **11.3%** |
| `cornell_box` | 753,885,512,940 | 685,905,974,124 | **9.0%** |

`macho-cows` does not move at all, because it has no specular material; that
zero is the control. The Cornell box moves least of the pair despite being the
most specular scene — its metals are enclosed, so a ray that skips a shadow
test still goes on to bounce. **The output is byte-identical, and that is the
pass condition:** `Eval` returns exactly `vec3(0.0f)` and the loop draws no
random numbers, so neither the arithmetic nor the RNG stream shifts. Verified
at both ends of the range: the 200x200 4-spp probe and the full 400x400 32-spp
render hash the same before and after. Any difference at all would have meant
the guard was throwing away real light.

Two things this settles about method. **Wall-clock could not have found it.**
Across three interleaved probe runs each way the means were 29,647 and 28,986
ms — 2% apart, inside a ±12% spread — while the triangle counter returned the
identical figure to the digit on all three runs. When a change is a 9% one,
only the deterministic instrument can see it. **And it had to go in before the
baseline.** Had the guard landed after the tree, the tree would have collected
credit for the 9% as well, with no way left to separate them.

**The triangle counter had to be added before the tree.** `g_triangles_tested`
was only incremented inside `BVH::Traverse`, so on the linear-scan path it read
zero. `BVH::CountTrianglesTested()` takes one add per scan with the whole face
count — identical to a per-triangle count, since the scan tests every face
unconditionally. Measured against the uninstrumented build it costs nothing
above noise; if anything the instrumented build ran faster, which is how you
know the difference is the machine.

**Counting cost more than the work it counted.** On `macho-cows` the iterative
traversal took ~225 ms with one shared `fetch_add` per counter per call, and
~36 ms with the adds removed. Tallies moved into a `thread_local` struct, and
`RenderBand` calls `BVH::FlushThreadStats()` once before returning; the threads
are joined before `ReportStats`, so the totals are complete.
`CountTrianglesTested` uses the same tally, so linear and tree pay the same
counting cost. That build ran in ~51 ms against ~36 ms with no counting, so
the counters still cost ~15 ms — but from back-to-back runs, not interleaved.
Re-taken interleaved against a build with the tally lines removed: `macho-cows` 48.0 vs 39.4 ms (30 rounds, counted slower in 29),
`cornell_box` 2960 vs 2462 ms (10 rounds, slower in all 10) — ~17–20%. A third
build kept the per-node increments but never touched `t_stats`, and ran as fast
as no counting (gaps 8.4 ms and 527 ms against the full build). So the
increments are free, and the whole cost is the once-per-call `thread_local`
access, which MinGW emulates with a call to `__emutls_get_address`. Hence
`RT_STATS`. Every timing before that carried this overhead on both sides of
each comparison: the ratios hold, but those absolute tree times are ~17% high.

**A first flush, from the `thread_local`'s destructor at thread exit, was
wrong in 18 of 30 runs:** some totals came up short, and some were off by
multiples of 2^32, as if freed memory had been read. MinGW emulates TLS, and its
thread-exit destructors are not reliable. The flush is now an explicit call and
the struct has no destructor; 30 of 30 runs then agreed to the digit.

**Locks in the hot path, found by the profiler.** The first profile of
`macho-cows` (64 spp) found 18–22% of worker time in `pthread_spin_lock`,
`pthread_getspecific`, `__emutls_get_address` and `pthread_once`, with
`RT_STATS` off. The source was `NonhierBox::IsHit`, which ran `std::call_once`
on every test to build its mesh lazily; libstdc++ on MinGW routes every
`call_once` through emulated TLS and `pthread_once`. The mesh is now built in
the constructor, which also fixes a leak and moves the box builds out of the
render threads. Interleaved, counting off, images byte-identical on seven
scenes: 1 spp 37.6 → 30.4 ms (30 rounds, faster in all 30); 64 spp 1770 → 1242
ms (10 rounds, faster in all 10). Every `macho-cows` time before this carried
that overhead in every mode.

**The background was decoded inside the timer.** Main-thread samples put
`lodepng_inflatev` on top: `Render` decoded the 3.3 MB PNG inside its own
timer, on every call. With `gr.set_background` removed (15 interleaved rounds
at 1 and 16 spp), the fixed cost went from 11.4 ms to −0.6 ms, i.e. nothing; the
texture lookups add ~2 ms per spp on top. Fixed the same day: `SetBackground`
decodes once, outside the timer, and setting the same path again reuses it.
Interleaved, 15 rounds: fixed cost 13.1 → 1.9 ms, `macho-cows` 1 spp 31.8 →
20.9 ms (faster in all 15), per-spp cost unchanged. Images and logs unchanged,
except that a missing texture now logs its error at `gr.set_background`. The
1 spp rows in the CSV from `73f524d` predate this fix and include the decode.

**The unculled tree is slower than the scan.** The rung B checkpoint expected
time "roughly unchanged". Measured: `macho-cows` at 1 spp tested 3,264,652,910
triangles in both modes (3537 ms linear, 6264 ms tree); `rtiow_final` at 32 spp
tested 110,607,031,216 in both (200,047 ms linear, 316,212 ms tree), one run
per mode. Repeated on `macho-cows` over 30 interleaved rounds after the flush
fix: every tree run gave 3,264,652,910 triangles and 2,296,561,595 nodes, every
linear run 3,264,652,910. Time, mean (sd, min–max): linear 4720 ms (628,
3408–5493), tree 9099 ms (1207, 6848–10865); a noisy session, ratio of means
1.9×. So the tree is 1.6–1.9× slower while doing the same triangle tests, plus
2.3 billion (`macho-cows`) and 70.3 billion (`rtiow_final`) node visits.

A first guess blamed cache misses from the shuffled `indices_` order. It was
wrong: the cow's vertices, faces and nodes all fit in L2. Two causes measured
instead. (1) `LinearScan` inlines `Mesh::IsTriangleIntersection`, since both
are in `mesh.cc`, while `Traverse` in `bvh.cc` calls it out of line per
triangle. A `-flto` build, 10 interleaved rounds: tree 8862 → 6952 ms, linear
4634 → 4864 ms (noise) — closing ~45% of the gap. (2) The rest is the walk
itself: 2.3 billion pops, leaf tests and direction branches that culling would
normally pay for. With culling on, `-flto` changes nothing measurable (43.9 vs
44.4 ms, 30 rounds each), because only ~0.5 million triangle tests are left.
`recursive` re-run here, 30 rounds interleaved with `iterative`: both gave
3,264,652,910 triangles and 2,296,561,595 nodes in all 30, and the same image
hash.

**Two findings from SAH.** (1) `IsTriangleIntersection` accepted a hit at
`t = NaN` when a ray ran parallel to the triangle's plane: "outside the range"
written as two comparisons lets NaN through, and a NaN `t_best` then lets every
later triangle win. The checks now accept only what is inside the range. No
scene image changed. (2) The one `BVH_VERIFY` mismatch in full-size
`cornell_box` under SAH is a graze: the triangle test accepts a ray passing 2
float steps outside a vertex, and SAH's tighter leaf box rejects it. *This
was taken to be why SAH's `cornell_box` image differs from median's in 278
pixels. It is not: the `nth_element` median tree renders SAH's image with no
`BVH_VERIFY` mismatch at all ([results](#results), 6 October).*
`tests/bvh_test.cc` checks every split and traversal against a linear scan, and
counts a disagreement as a graze, not a failure, only when the hit triangle's
own box also rejects the ray.

**The bench's fixed order biased it.** Whichever configuration ran second
measured ~6% slow on 30 ms scenes, enough to flip `nonhier2` from "SAH 7%
slower" to "5.5% faster". The script now rotates the order every round.
Comparisons made with the fixed order, including the 5 October CSV rows, can
carry that bias at the few-% level.

#### Design decisions

**Why recursive first.** The recursive traversal is the algorithm written as
its own definition — test the box, descend into both children, keep the nearer
hit — so it is the version most likely to be right first time. Once it passes
`BVH_VERIFY` it becomes the reference the iterative version is checked against,
the role `LinearScan` plays for the tree. The iterative version swaps call
frames for an explicit stack of node indices: an optimisation, which needs
something correct to be compared with. *(In practice the ladder was climbed out
of order: the iterative traversal was written first. Both checkpoints and rung
C's gate have since been run against both.)*

**The invariant that makes the comparison clean.** If both traversals descend
into children in the same order, they visit the same nodes and test the same
triangles in the same sequence. Their counts must then agree **to the digit**,
and their images must hash the same; only the clock may differ. So a difference
in the counts is a bug in one of them, never a speedup — the same argument that
let the triangle counter see the 9% guard that wall-clock could not. Whenever
the child order changes, it changes in both.

**`Build()` stays recursive.** It runs once per mesh at load, outside the
`done in N ms` timer, and a median split bottoms out around depth 13 even for
all 21,084 of the Cornell box's triangles in one mesh
(log2(21,084 / 4) ≈ 12.4), so there is no call stack to overflow. An iterative
build buys nothing a benchmark can show unless the build-stats line says
otherwise; it is the last, optional item in rung D.

#### After step 9: rung D improvements

Each is applied to both traversals, gets a written prediction first, and gets
its own bench row. **Every number so far is at 20 threads on 14 cores:** each
P-core's two hyper-threads share its L1 and L2, and each 4-E-core cluster
shares one 2 MB L2, so a thread's effective cache is smaller than the per-core
figures below. Bench the layout items with `RT_THREADS` (added 6 October) at 1
thread (the per-core cache effect, isolated) and at 20 (throughput, including
contention for the shared L3 and memory). A layout change may matter more at 20
than at 1.

- [ ] **Test the children at the parent.** *Proposed 6 October.* Pop only
      nodes already known to be hit. At an interior node, test both children's
      boxes, push only those that hit, and push the farther one first, ordered
      by the two `t_near` values rather than the split-axis sign. Push each
      child together with its `t_near`, and when it is popped, drop it without
      touching the node if `t_best` has shrunk below that `t_near`. Box tests
      stay about the same (every child of a visited node is still tested once);
      what should fall is pushes, pops and nodes loaded. Define the counters
      before predicting: "nodes visited" now means popped, so add a box-test
      count beside it. A missed child's node is still read for its box until
      nodes hold their children's boxes — the wide BVH's layout, below; this is
      its binary form.
- [ ] **A 32-byte node, two per cache line.** Measured 5 October: `BVHNode` is
      44 bytes, so on this i7-12700H (64-byte lines; L1d 48 KB per P-core,
      32 KB per E-core; L2 1.25 MB per P-core; L3 24 MB) a node often
      straddles two lines. The pre-order build makes `left_child` always
      `i + 1`, so drop it. Put `right_child` (interior) and `first_index`
      (leaf) in a union, and make `index_count` a `uint16_t` and `split_axis` a
      `uint8_t`: 24 + 4 + 2 + 1 + 1 pad = 32, `alignas(32)`, which is pbrt's
      `LinearBVHNode`. Counts and hashes must not move; only the clock may.
      Prediction to write down first: the cow's whole working set is ~380 KB,
      L2-resident, so expect a modest gain (5–15%), larger on bigger meshes.
- [ ] **Leaf-ordered triangles.** *After the node.* A leaf test now reads
      `indices_[k]`, then `faces[f]` (3 x `size_t`, 24 bytes), then three
      scattered vertices: up to five lines for 36 bytes of data. After the
      build, copy each triangle's three corners in leaf order, so a 4-triangle
      leaf is 2–3 consecutive lines with no lookups through other arrays.
- [ ] **A wide BVH, 4 or 8 children per node, with a SIMD slab test.** *After
      the leaf-ordered triangles.* Build the binary SAH tree as now, then
      collapse it by pulling grandchildren up into their grandparent. Store a
      node's child boxes as arrays (`min_x[4]`, `min_y[4]`, ...) so one SSE
      (4-wide) or AVX2 (8-wide) instruction tests every child at once; this
      machine has AVX2, not AVX-512. Depth falls from log2 N to log4 N or log8 N
      (the cow: ~6 levels instead of 11–15), so fewer stack operations and
      dependent loads. This is the shape Embree builds, and so what Cycles
      traverses on the CPU. Widths are powers of two because SIMD lanes are; a
      3-wide node would leave a lane idle on every test. The gate changes:
      visit order differs from the binary tree, so node counts will not match.
      `BVH_VERIFY` must stay silent. The image should hash the same — the
      leaves are unchanged and collapsing only removes intermediate boxes, so
      it can never cull more. A differing pixel is acceptable only as an exact
      tie (two triangles at the same `t`, broken by visit order), as between
      splits.
- [ ] *Optional:* a `kLeafSize` sweep (1, 2, 4, 8, 16). It is a compile-time
      constant today; make it an environment override first so the sweep runs
      on one binary.
- [ ] *Optional:* iterative `Build()`, only if the build-stats line shows build
      time is a meaningful fraction of render time.

---

### Step 9 — Textures

| | |
|---|---|
| **Goal** | Procedural checker first — it makes UV seams and winding errors visible instantly. Then image textures with bilinear sampling. Normal maps last |
| **Done when** | A textured **OBJ** model matches a reference render, and you understand why your first normal map attempt looked wrong |
| **Status** | **Done 9 October.** Exit measured against Blender's Cycles |
| **Cut first** | Normal maps |

**Restated from glTF deliberately.** There will be no glTF loader by the
deadline, and scoring this step against a loader that is out of scope would
drag step 7 back in through the back door. The OBJ path is the reference
instead.

**Following the book.** The pieces track *Ray Tracing: The Next Week*,
chapter 4, section by section, translated into this codebase's style: Google
names (`SolidColor`, members ending `_`), `float` and `glm::vec3`, pointer
out-parameters, `HitRecord` getters, and Lua `gr.*` constructors in place of
scenes hardcoded in `main`. Each section still has to pass its gate here; the
book has no tests. Pieces 4 and 6 (OBJ UVs, the textured OBJ) go beyond it.
One trap it does not mention: this pipeline is linear (step 2), so an image
texture must be `DecodeSrgb`'d on load, as the environment map is.

*Where you stand:* **done 9 October** — every piece passed its gate, and the
exit render matches Cycles (see the exit below). `Eval`, `Pdf` and `Sample`
take the `HitRecord`; `LambertianMaterial` reads its albedo from a
`Texture`; `RT_VIEW=albedo` reads back the scene's `kd` exactly (Cornell
white 0.73 is 186). `gr.checkered` cuts cubes from space;
`gr.uv_checkered` paints cells in (u, v), which spheres now fill in through
`SphereUV`, checked against the book's six axis values in `texture_test`.
`assets/scenes/uv_checker.lua` shows both, and `RT_VIEW=uv` shows the
sphere seam that a whole number of columns hides. 19 renders hashed
identical across all of it. `gr.image_texture` loads a PNG through lodepng,
decodes it to linear once, and samples nearest-neighbour; `texture_test`
pins its orientation with `uv_grid.png`, whose four quadrants each have
their own colour, and `assets/scenes/image_texture.lua` wraps that and a
Jupiter map onto spheres. Textures are not in git (`.gitignore`, except
the `uv_grid.png` fixture), so a missing image logs a warning and renders a
grey-and-white placeholder checker; `render_test` holds that at exactly 128
and 77 in a furnace. Meshes now read `vt`: each face keeps its corners'
UV indices in a `TriangleUV` array beside `faces_` — not in `Triangle`,
which the BVH reads in its inner loop — and the triangle test hands back
beta and gamma so the nearest hit alone interpolates. `mesh_test` checks
that on a square of known UVs, by BVH and linear scan, and was checked in
turn by swapping the two weights: it fails. `assets/scenes/mesh_uv.lua`
shows the SMG's unwrap (it showed the Lamborghini until 10 October, which
has no recorded licence); the spaceship's UVs are a palette strip,
0.06 x 0.002, so it shows almost nothing. Boxes still set no (u, v).

#### The pieces

Each piece has one new idea and one check. Commit after each gate.

| # | Piece | Check |
|---|---|---|
| 1a | Pass the `HitRecord` into the BSDF (option A below) | Byte-identical renders; `bsdf_test` numbers unchanged |
| 1b | RTNW 4.1: `Texture` / `SolidColor`, `u`/`v` in `HitRecord`; Lambertian reads its albedo from a texture | Byte-identical again; add `RT_VIEW=albedo` |
| 2 | RTNW 4.2: spatial checker, from the 3D hit point — no UVs needed | A checkered floor |
| 3 | RTNW 4.3: sphere UVs fill `HitRecord`'s `u`/`v`; UV checker | The book's known UV values as a test; the checker wraps a sphere; add `RT_VIEW=uv` |
| 4 | OBJ `vt` parsing, barycentric UVs (`IsTriangleIntersection` must output the barycentrics) | The checker on a mesh shows its seams — **met 9 Oct** |
| 5 | RTNW 4.4–4.5: image texture, nearest-neighbour as the book does, then bilinear | A textured sphere — **met 9 Oct**, nearest-neighbour; bilinear not started |
| 6 | **Exit:** a textured OBJ against a reference render | **Met 9 Oct** — see below |

#### The exit, measured against Blender

`assets/scenes/textured_ship.lua` renders "Cartoon spaceship" by
pinguinoconpulgares (CC-BY-4.0; credit in the scene and in
`assets/models/cartoon_ship_license.txt`) with its base-colour image.
A Blender script (kept out of the repository) rebuilds the same scene in
Blender 5.0 and renders it in Cycles: the same OBJ and PNG through Blender's own
importer, y-up mapped to z-up, a vertical 35° field of view, a one-pixel
box filter, Diffuse BSDFs with the image sampled 'Closest', the floor
checker rebuilt from math nodes, and the linear EXR tone-mapped with this
renderer's Reinhard and sRGB curve. At 256 spp each:

    mean RGB, raytracer    121.94  139.57  139.31
    mean RGB, Cycles       122.11  139.62  139.27
    mean |difference|        2.92 / 255

`docs/images/textures/step9-05-textured-ship-vs-blender.png`. What differs is noise
at the checker's hard edges and in the hull's shaded undersides, not where
the image lands. The pose matches too: the model was exported tipped, and
both renderers agree on it.

**What the ship comparison does not claim.** The model has six materials,
and three of them — the cockpit, a black trim, a yellow part — are flat
colours, not the texture. This renderer reads no `usemtl`, so every face
reads the image, and the Blender script does the same to compare like with
like. So it matches Blender given the same simplification, not the artist's
look. Step 7's glTF carries the materials; rendering that against Blender is
the full claim.

**A second model, the clean case: the SMG.** "SMG GUN Remastered" by
ROHIT3DMODELS (CC-BY-4.0; credit in the scene and in
`assets/models/smg_gun_license.txt`). `assets/models/smg_gun.obj` has
one material on every face, UVs over the whole of [0, 1], and its own
4096 x 4096 PBR set in `assets/textures/smg_gun/`. Only the base colour is
read — the diffuse here is Lambertian, so normal, roughness, metallic, AO,
height and emission have nothing to drive yet — and its Blender twin, from
the same script, uses the same Diffuse BSDF on it. That is
the one simplification, made on both sides, and it costs no part of the
model's colour, as the ship's flat materials did. `assets/scenes/smg_gun.lua`,
256 spp each:

    mean RGB, raytracer    116.28  138.90  142.72
    mean RGB, Cycles       116.30  138.92  142.73
    mean |difference|        2.36 / 255

`docs/images/textures/step9-06-smg-gun-vs-blender.png`: decals, panel lines and small
text land identically, and read the right way round, so neither u nor v is
flipped. The difference image holds only noise and faint texel edges: the
4096-texel map is drawn at about a tenth of its size, nearest-neighbour, and
the two renderers' samples land on different texels of the same footprint —
the minification the mipmap experiment in the backlog is for. Its 78 `g`
groups import into Blender as one object, so the script joins only when
there is more than one. A comparison script, also kept out of the
repository, makes both sheets and prints these numbers.

The drone was tried first and dropped: one material, but its texture did not
ship with it — the `.mtl` and `.fbx` point at a file on the author's
machine.

**Two bugs found on the way, one in each renderer's setup.**

- *The script's, first.* The OBJ holds six `o` objects; Blender imports
  each separately, and the first draft moved and painted only one, leaving
  five white parts behind at the original height. The raytracer reads the
  whole file as one mesh, so the script now joins them first. The
  difference image showed it at once: whole parts, not texels.
- *The renderer's.* Concentric rings on every checkered floor were taken
  for the checker flipping between cube layers at y = 0. The albedo view
  said otherwise — exactly two colours, no rings — so the rings were
  shading: self-intersection. `NonhierSphere` subtracted the ray origin from
  a centre 1000 units away in float, where one step is 6e-5, landing hit
  points inside the ground sphere ten times deeper than the surface offset
  lifts a bounce ray. It now solves in double. **Byte-identical renders end
  here, deliberately:** every scene with a large sphere brightens (`simple`
  by 1.40/255 in mean, `macho-cows` 1.26) — the light the false shadowing
  absorbed — while every furnace keeps its mean to two decimals. Later
  gates need a baseline built after this change.

#### Images for the write-up

All in `docs/images/textures/` (`renders/` is gitignored), numbered in the order a
post would show them. Each is rebuilt by its scene at that scene's own spp,
run from the repo root; `RT_VIEW=uv` in front gives the `-uv-view` ones.

| Image | Shows | Made by |
|---|---|---|
| `step9-01-spatial-checker.png` | The checker cut from space: no UVs | `checkered_floor.lua` |
| `step9-02-uv-checker.png`, `-uv-view.png` | UV checker on spheres beside the spatial one; the seam only the UV view shows | `uv_checker.lua` |
| `step9-02-uv-checker-cube.png` | The same, with a spatially checkered cube in front: square cells on flat faces | `uv_checker_cube.lua` |
| `step9-03-image-textures.png` | `uv_grid.png` the right way up, and a Jupiter map | `image_texture.lua` |
| `step9-03-missing-texture-placeholder.png` | The same scene on a fresh clone: Jupiter's file absent, the placeholder in its place | `image_texture.lua` with `jupiter_map.png` moved away |
| `step9-04-mesh-uvs-smg.png`, `-uv-view.png` | The SMG's own unwrap from its `vt` lines: islands, seams, stretch | `mesh_uv.lua` |
| `step9-04-mesh-uvs-smg-unwrap.png` | Each UV island its own colour, on the gun and in the unwrap | `scripts/make_uv_unwrap_figure.py` (renders `mesh_uv_islands.lua`) |
| `step9-05-textured-ship-vs-blender.png` | The exit: raytracer, Cycles, difference | `textured_ship.lua` at `RT_SPP=256`, then the Blender and comparison scripts (not in the repository) |
| `step9-06-smg-gun-vs-blender.png` | The clean-case twin: one material, full UVs | the same, with `smg_gun.lua` |
| `step9-07-smg-gun.png` | The SMG on its own, 64 spp: a hero image | `smg_gun.lua` |
| `step9-wrong-floor-rings.png` | **Wrong:** self-intersection rings, before the double-precision sphere | `mesh_uv.lua` built with `primitive.cc` from `a6c1350` |
| `step9-wrong-blender-one-of-six-parts.png` | **Wrong:** the script painting 1 of the ship's 6 parts | the Blender script with its `join()` removed, then the comparison script |

The Jupiter map is not in git (170 MB, `assets/textures/` is ignored), so
`step9-03-image-textures.png` is the only copy of that render that is.

**Credits a post must carry.** Every licence below requires the credit
wherever the image is shown — under the image or in the post's credits, with
the links:

- `step9-05` and `step9-wrong-blender-one-of-six-parts`: "Cartoon spaceship"
  by pinguinoconpulgares, from Sketchfab
  (`assets/models/cartoon_ship_license.txt` has the line to paste).
- `step9-04`, `step9-06` and `step9-07`: "SMG GUN Remastered" by
  ROHIT3DMODELS, from Sketchfab, CC-BY-4.0
  (`assets/models/smg_gun_license.txt`).
- `step9-03` (both): "Merged Cassini and Juno global map of Jupiter",
  processed by Björn Jónsson, CC BY 3.0, with the full agency credit line in
  `assets/textures/jupiter_map_license.txt` — kept in git although the map
  itself is not.

- `step8-baseline-cornell.png` (and any `cornell_box` render): "CAR Model"
  by Ignition Labs, from Poly Pizza, CC BY 3.0
  (`assets/models/Lamborghini_Aventador_license.txt`).

- Any render with the drone (`cornell_box`, `cornell_vehicles`): "Drone"
  by NateGazzard, from Poly Pizza, CC BY 3.0
  (`assets/models/Drone_license.txt`). Its source was found on 24 November;
  until then the drone was the one model that kept those renders out of a
  post.

Step 8's scenes use the low-poly spaceship, "Spaceship" by Quaternius:
CC0, so no credit is required, though one is given
(`assets/models/spaceship_license.txt`). It appears in `rtiow_final.lua`
and `cornell_box.lua`, and so in step 8's benchmark figures.

#### How a texture reaches the material

A texture needs to know where the hit is: the point now, the UV later. `Eval`,
`Pdf` and `Sample` receive only directions and a normal, so they cannot ask.
Two ways to fix that were weighed on 6 October.

- [x] **A: pass the `HitRecord` into the BSDF.** *Done 6 October, in step 9.*
      `Eval`, `Pdf` and `Sample` take the hit record in place of `normal`,
      which it already carries. That is the book's `scatter(r_in, rec, ...)`.
      It is about 30 mechanical edits: 18 overrides (6 materials x 3) and
      14 call sites in `integrator.cc`, `bsdf_test.cc` and `bsdf_probe.h`,
      where a `HitWithNormal(n)` helper keeps the tests reading as before.
      Two gates, each byte-identical:
      - **1a, the signature alone.** Watch one trap: `integrator.cc`
        normalises the normal into a local, but the record still holds the
        primitive's unnormalised one. Write the normalised normal back with
        `record.SetNormal` before the BSDF is called, or every shade
        changes. `bsdf_test`'s numbers must not move. **— met 6 Oct:** the
        write-back is `hit.SetNormal(normal)` in `RayTraceRgb`, and the
        materials read `hit.GetNormal()` without normalising again, since a
        second `normalize` of a unit vector can move it by an ulp.
      - **1b, `Texture::Value(u, v, p)`, as RTNW 4.1 has it.** A
        `SolidColor` texture, and `LambertianMaterial` holding a
        `std::shared_ptr<Texture>` where `albedo_` was; Lua's `kd` becomes a
        `SolidColor`. `HitRecord` gains `u` and `v`, defaulting to 0, and the
        material unpacks them: `Value(hit.GetU(), hit.GetV(),
        hit.GetHitPoint())`. *Changed 6 October* from
        `Value(const HitRecord&)`: the record carries the data either way,
        but taking coordinates keeps `Texture` from depending on `HitRecord`
        — the material already knows both — which is also how a texture node
        sees a shading point in Cycles. Add `RT_VIEW=albedo` here.
        **— met 6 Oct.** The view asks `Material::Albedo(hit)`, a query
        every material answers and the integrator never calls: the texture
        for a Lambertian, `kd` for Blinn-Phong, the tint for a mirror or
        metal, white for glass.
- [ ] **B: resolve the material at the hit, then evaluate by direction.**
      *Later, after the deadline; not step 9.* The integrator first asks the
      material for its BSDF at this hit, `material->At(hit)`, with every
      texture already looked up, and `Eval`/`Pdf`/`Sample` go back to
      directions only, so the BSDF tests need no hit record at all. It is
      more new code than A, which is why A ships now. It is here because it
      is how production renderers are built: pbrt's `Material::GetBSDF`
      returns a BSDF for one shading point, and Cycles evaluates the shader
      graph at the hit into closures before any closure is sampled. Doing it
      is the way to see that split from the inside, and it is the answer to
      "how would you structure this at scale?" The gate is the one A met:
      byte-identical renders, unchanged `bsdf_test` numbers.

---

### Next Week 5 — Perlin noise

| | |
|---|---|
| **Goal** | A solid noise texture, built up as *Ray Tracing: The Next Week* chapter 5 builds it, one version at a time, each saved as an image for the write-up |
| **Done when** | The book's marble renders on its two-sphere scene, each version's test passes, and the baseline is still identical |
| **Status** | ✅ **Done 27 October**: v0 to marble in one day |

A texture, so it sits beside step 9: `Perlin` in `src/scene/perlin.h/.cc`,
`NoiseTexture` in `texture.h`, `gr.noise()` in Lua, and
`assets/scenes/perlin.lua`, the book's ground and ball. The tables come
from their own seeded `Rng`, not the render's, so the pattern is the same at
any thread or sample count. One deliberate change from the book: the cell is
found with `floor`, not an `int` cast, which would merge the two cells
either side of zero (the trap step 9's checker met). The test for it fails
with the book's cast and passes with `floor`.

- [x] **v0, white noise per cell (5.1).** One random grey per cell of a
      lattice 1/4 unit on a side. `texture/perlin` tests: one seed gives one
      pattern, values stay in [0, 1), constant inside a cell, the cells
      beside zero differ. **— met 27 Oct.**
      `docs/images/textures/nw5-01-white-noise.png`.
- [x] **v1, trilinear interpolation (5.2)** of the cell's 8 corners. The
      constant-in-a-cell test goes; in its place, noise is continuous across
      a cell face. **— met 27 Oct.** `docs/images/textures/nw5-02-trilinear.png`.
- [x] **v2, Hermite smoothing (5.3)** of the interpolation weights, so the
      grid lines stop showing. **— met 27 Oct.**
      `docs/images/textures/nw5-03-hermite.png`.
- [x] **v3, a scale (5.4), then random unit gradients (5.5).** True Perlin
      noise, in [-1, 1], shown through `0.5 * (1 + noise)`. `gr.noise(scale)`.
      **— met 27 Oct.** `docs/images/textures/nw5-04-scaled.png`,
      `docs/images/textures/nw5-05-gradient.png`.
- [x] **v4, turbulence (5.6) and marble (5.7).** Seven octaves summed;
      marble is `0.5 * (1 + sin(scale * p.z + 10 * turb))`. **— met 27 Oct.**
      `docs/images/textures/nw5-06-turbulence.png`, `docs/images/textures/nw5-07-marble.png`.

**Tests, as they stand** (`texture/perlin`): one seed gives one pattern;
continuous across cell faces on all three axes; negative cells repeat every
256 like any others, which fails with an `int` cast in place of `floor`; and
the texture is the marble formula. The value-noise tests of v0 went with the
switch to gradients, since gradient noise is in [-1, 1] and zero on the
lattice.

**The images** use this project's scene, not the book's: a cube the ball's
size beside it on a plain grey ground, seen from higher and further back.
Only the ball and cube carry the noise, and the cube's flat faces show
the texture is solid -- the pattern runs straight across each face and on
round the edge. All seven were rendered from the commit that held each
version (`fd9d59c`, `075f3bb`, `c93b837`, `b0d0799`, `b565e0e`) with that
one scene. v3's image comes from `b0d0799` with the texture reading
`0.5 * (1 + noise)`, as the book has it; turbulence is at scale 1, as the
book's `turb(p)` is.

---

### Next Week 6 — Quads

| | |
|---|---|
| **Goal** | A flat parallelogram primitive, as *Ray Tracing: The Next Week* chapter 6 builds it: the shape the Cornell box, the area lights and the smoke boxes still to come are made from |
| **Done when** | The book's five-quad scene renders, the hit and its (u, v) are tested, and the baseline is still identical |
| **Status** | ✅ **Done 28 October** |

`Quad` in `src/geometry/primitive.h/.cc`, `gr.quad(name, corner, u, v)` in
Lua, and `assets/scenes/quads.lua`, the book's scene. A quad is a corner q
and the two edges u and v leaving it; the edges' lengths are its side
lengths. Before it there was no flat primitive at all: floors were a huge
sphere or a scaled `plane.obj`.

The constructor works out, once, the unit normal, the plane constant
`d = n·q`, and `w = cross(u, v) / |cross(u, v)|²`. A hit solves the ray
against the plane, then writes the point as `q + α·u + β·v`, with
`α = w·cross(p − q, v)` and `β = w·cross(u, p − q)`, and keeps it if both
are in [0, 1]. (α, β) is the hit's (u, v). A ray parallel to the plane
divides by zero, and the inf or NaN fails the range test, so it needs no
case of its own. Three choices of this project's own:

- **Held in double**, as `NonhierSphere` works, so a hit far down the ray
  still lands on the plane.
- **The normal turned to face the ray.** The sphere's outward normal
  always does, a quad's two faces cannot both, and Lambertian `Eval` is
  zero below the surface, so without the turn a quad's back renders black.
  A glass quad therefore always reads as entering; a sheet has no inside.
- **No bounding box.** There is no scene-level BVH (`SceneNode::IsHit`
  loops over its children), so the book's `set_bounding_box` and
  `pad_to_minimums` would have no caller. Both come back with a top-level
  BVH, if the final scene (chapter 10) needs one.

**Tests** (`quad/hit`, on a quad skewed, tilted out of every axis plane,
with unequal edges): a ray lands at its (α, β) and reports them as (u, v);
points just past each edge, and a ray beside the quad and parallel to it,
miss; the normal faces the ray from either side. Four planted bugs each
turn a test red: `w = n/|n|`, α and β swapped, the normal not turned, and
`α <= 1.1`.

**The image**, `docs/images/next-week/nw6-01-quads.png`: the book's open box of five
coloured walls. `RT_VIEW=uv` shows each wall black at its corner, red
along u and green along v; `RT_VIEW=normal` shows each wall one flat
colour, every normal toward the camera.

### Next Week 7 — Lights

| | |
|---|---|
| **Goal** | Emissive surfaces, as *Ray Tracing: The Next Week* chapter 7 builds them: a quad or a sphere that gives off light, so a room can be lit by its own lamp instead of a point light |
| **Done when** | The book's simple-light and empty Cornell box scenes render, emission is tested, and the baseline is still identical |
| **Status** | ✅ **Done 28 October** |

`Material::Emitted(hit)`, black by default, and `DiffuseLight` in
`src/scene/material.h/.cc`; `gr.diffuse_light{ radiance = ... }` in Lua,
taking a colour or a `gr.texture`. The integrator adds
`throughput · Emitted(hit)` at every hit, before the BSDF is sampled.
How the book maps onto this code:

- **The book's `scatter() == false` is `pdf = 0`.** `DiffuseLight::Sample`
  writes a zero pdf, and the integrator already ends a path on one, so a
  light needs no new control flow: its emission is counted and the path
  stops.
- **It is still a `Material`**, so it must override the pure-virtual
  `Eval`/`Pdf`/`Sample`/`Albedo`: zero, zero, `pdf = 0`, and its own colour
  for `RT_VIEW=albedo`. Emission moves onto the geometry with NEE; see the
  [design note in step 10](#design-emission-moves-from-the-material-to-the-geometry).
- **Two-sided**, as in the book's chapter 7. `Quad` turns its normal toward
  the ray, so there is no front face to test until `HitRecord` gains one.
- **Radiance is not clamped to [0, 1].** It is not a reflectance: the
  Cornell lamp is 15.

**Tests** (`bsdf/diffuse-light`): a light emits its radiance, above 1, and
its `Sample` returns pdf 0 and a zero BRDF; a Lambertian and a dielectric
emit nothing. **Baseline:** all 18 renders byte-identical after the
integrator change: adding `+0.0f` to the radiance total changes no bits.

**The images:**

- `docs/images/next-week/nw7-01-simple-light.png` (`simple_light.lua`): the book's
  Perlin ground and sphere, lit by an emissive quad and sphere on a black
  background.
- `docs/images/next-week/nw7-02-cornell-empty.png` (`cornell_quads.lua`): the book's
  empty Cornell box, six quads and a 130 × 105 lamp of radiance 15, at
  600², 200 spp, depth 50: **4.23 s** on 20 threads. Heavy noise
  everywhere, because a path only finds the lamp by hitting it. **This is
  the "before" image for the NEE post**: keep these settings fixed. Going
  to 600 spp reduces the noise by only √3 ≈ 1.7×; NEE is the real fix.

### Next Week 8 — Instances

| | |
|---|---|
| **Goal** | Place one object several times, moved and turned, as *Ray Tracing: The Next Week* chapter 8 does with its `translate` and `rotate_y` wrappers |
| **Done when** | The book's Cornell box with its two blocks renders |
| **Status** | ✅ **Done 29 October**, with no new C++ |

The book moves the **ray** into an object's own space, intersects there,
and moves the hit back out. A `gr.node` transform already does exactly
that: each node holds a matrix, and its `IsHit` applies the inverse to the
ray before testing its children. It also goes further than the book:
rotation about any axis, and scale.

The stricter, industry meaning of instancing is **one geometry in memory,
placed many times**, and the scene graph has that too: in `instance.lua` the
same `arc` node sits under six rotated parents, so the graph is a DAG, not a
tree. In Vulkan or Embree terms, a shared mesh with its BVH is a BLAS, and
each parent node is one instance in the TLAS. What is missing is the TLAS
*itself*: `SceneNode::IsHit` loops over every child. That is the top-level
BVH, in this week's plan for chapter 10.

`assets/scenes/cornell_blocks.lua` holds `box(name, a, b, material)`: the
book's `box()` in Lua, six `gr.quad`s under one node. It is Lua because it
adds no math, only arranges quads that are already tested; it moves to a
shared Lua file when chapter 10 needs it too, and to C++ only if a slab-test
box primitive measures faster. Lambertian only: a `Quad` turns its normal
toward the ray, so a glass box could not tell entering from leaving.

Each `rotate`/`translate` call composes onto the left of the node's matrix,
so the calls apply **in the order written**. Rotate first, so a box turns
about its own corner; the other order swings it around the room's origin.

**The image**, `docs/images/next-week/nw8-01-cornell-blocks.png`: the tall block
turned 15° at the back left, the short one −18° at the front right, at the
same settings as the empty box (600², 200 spp, depth 50). **10.28 s,
against 4.23 s empty**: three times the quads (18 against 6) cost 2.4× the
time, which is the cost of the child loop, and the reason chapter 10's
2,400 quads need the top-level BVH.

### Next Week 9 — Volumes

| | |
|---|---|
| **Goal** | A constant-density medium, as *Ray Tracing: The Next Week* chapter 9 builds it: a boundary shape filled with smoke or fog that scatters light inside it |
| **Done when** | An albedo-1 medium vanishes in the furnace, the book's smoke Cornell box renders, and the baseline is still identical |
| **Status** | ✅ **Done 30 October.** All 33 tests pass, including the isotropic, slab-transmission and medium-furnace tests; all 18 baseline renders byte-identical; the smoke box renders at the book's settings in 12.95 s |

Two new types, as in the book:

- **`ConstantMedium : Primitive`** wraps a boundary primitive and a
  density. It finds where the ray enters and leaves the boundary, draws a
  distance `−ln(u) / density`, and reports a hit there if it falls inside.
- **`Isotropic : Material`**, under the book's name. Its phase function is
  uniform over the sphere: `Eval` is `albedo / 4π`, `Pdf` is `1 / 4π`,
  `Sample` a uniform direction.

Two changes the book doesn't need:

- **The ray carries the `Rng`.** `IsHit(Ray&, t0, t1, HitRecord&)` takes no
  generator, and the free-flight distance needs one. Putting it on the ray
  leaves every existing `IsHit` signature alone.
- **No cosine inside a volume.** The integrator weights each bounce by
  `brdf · cosθ / pdf`; a phase function has no surface, so no cosine.
  `Material::HasSurface()`, true by default and false for `Isotropic`,
  tells the integrator to skip it. Without this the smoke comes out too
  dark, by the average cosine.

**The ladder**, each rung with its own check:

1. `Isotropic` alone: `Eval / Pdf` equals the albedo for every
   direction, and sampled directions average to zero. Tests in `bsdf/`.
2. `HasSurface()` in the integrator: all 18 baseline renders still
   byte-identical, since no existing material overrides it.
3. `ConstantMedium` with the `Rng` on the ray: a test that the fraction of
   rays passing through a slab of thickness *d* matches `e^(−density·d)`.
4. The furnace: an albedo-1 medium in a uniform environment is invisible,
   as the albedo-1 sphere was in step 3. This catches a missing or extra
   cosine.
5. The book's `cornell_smoke` scene: the two blocks of `cornell_blocks.lua`
   as black and white smoke, saved as `docs/images/next-week/nw9-01-cornell-smoke.png`
   at the same settings as the other Cornell images.

**Anisotropic scattering**, after the book. Real fog and haze scatter
mostly forward. `Anisotropic : Material` takes the Henyey--Greenstein
phase function's `g`, the mean cosine between the old and new directions:
0 is isotropic, towards 1 forward, towards −1 backward. Its ladder:

1. Scaffolding ✅ *1 Nov*: the class, `gr.anisotropic{ albedo, g }`, and
   `Phase` / `SamplePhase` hooks that are still uniform; Lua refuses any
   `g` but 0. Check: at `g = 0` it matches `Isotropic` exactly, value for
   value and draw for draw.
2. `Phase` becomes Henyey--Greenstein. Check: it integrates to 1 over the
   sphere for several `g`, and `Eval / Pdf` is still the albedo.
3. `SamplePhase` draws from it by inverting its CDF. Check: the sampler
   agrees with `Pdf`, and the mean cosine of the draws is `g`. Lua then
   accepts any `g` in (−1, 1).
4. The furnace with `g = 0.8` and `g = −0.5`: still invisible.
5. `cornell_smoke` with forward-scattering smoke beside the isotropic
   render.

Making the smoke box fast is chapter 10's ladder, below: both final scenes
are benched together.

### Next Week 10 — The final scene, and the top-level BVH

| | |
|---|---|
| **Goal** | Both final scenes, chapter 9's smoke box and chapter 10's everything-scene, rendered **immensely** faster, by giving the scene graph the BVH meshes already have |
| **Done when** | See [Definition of done](#definition-of-done-next-week-10), below: correct, ≥40× and ≥3× faster (doubled 1 November), the book's final frame rendered, every number recorded |
| **Status** | ✅ **Done 3 November**, ahead of the WebGPU plan (`ENGINEERING.md`, "Revised 1 November", is on hold). Rungs 1 (bounds) to 4b (small-node scan) done 2 November, measured directly against `before`: `nw_final` **106×** (≥40× **met**), `cornell_smoke` **3.14×**, every round 3.06× or more (≥3× **met**), both images byte-identical to `before` throughout. Rung 5, 3 November: the book's frame, 800², depth 40, 1,000 spp, in **154 s**, where `before` would take about 4.2 hours. Its row is copied into Making it fast, which ends **The Next Week** |

**Where the time goes.** `SceneNode::HitChildren` tests every child, in
order, for every ray. Meshes escaped that in step 8 with their own BVH, but
nothing above a mesh did. `nw_final.lua` puts 400 boxes (2,400 quads) under
one node and 1,000 spheres under another, so each ray makes ~3,400
intersection tests where a tree would make a few dozen. Chapter 8 already
showed the cost: three times the quads, 2.4× the time.

The smoke box is different: only eight children, so a tree buys little.
Its cost is the media. Each ray tests each medium's boundary twice (entry,
then exit), and each boundary is six quads under a turned node. Its big
win, fewer samples for the same noise, is NEE in [Making it
fast](#making-it-fast); this ladder only makes each of its rays cheaper.

**Before-numbers, 29 October** (20 threads, i7-12700H, release build):

| Scene | Settings | Time |
|---|---|---|
| `cornell_smoke.lua` | 600², 200 spp, depth 50 (the book's) | **12.95 s** |
| `nw_final.lua` | 300², 16 spp, depth 8 (cut down; the book: 800², 10,000 spp, depth 40) | **29.3 s** |

At this cost the book's own settings would take about 35 hours. Each rung
below is benched the same way: 5 runs, the median, before and after, into
`docs/data/nw10-speed.csv`.

**Results by rung**, filled in as each one lands, so every optimisation's
own share is on record, not just the total. Each rung is benched with
`scripts/bench_ab.sh`, which alternates two binaries inside every round
(ABBA order) and reports the geometric mean of the per-round ratios; it
aborts if the images differ, unless given `-d`. *This rung* is a paired
bench against the previous rung's saved binary
(`build/raytracer-<rung>.exe`); *total* is a paired bench against
`build/raytracer-before.exe`. The ms columns are the medians from the
*total* bench: they are true within that session only, since this laptop
throttles (the before binary itself measured 29.3 s, 35.5 s and 41.0 s on
different runs), and they aren't pass/fail.

| Rung | Label | `nw_final` ms | this rung | total | `cornell_smoke` ms | this rung | total | Image |
|---|---|---|---|---|---|---|---|---|
| Before | `cbb25e9:before` | 37,129 (in rung 2's session) | — | 1× | 16,514 (in rung 2's session) | — | 1× | reference |
| 1 Bounds ✅ 1 Nov | — | not benched: nothing calls it yet | | | | | | identical (18 of 18) |
| 2 Cull ✅ 2 Nov | `rung2` | 1,312 | **29.8×** (25.4–37.7) | 29.8× | 9,738 | **1.76×** (1.62–1.86) | 1.76× | identical: both md5s match `before`, baseline 18 of 18 |
| 2b Identity skip ✅ 2 Nov | `rung2b` | 1,153 | 1.03× (0.97–1.08), within noise | ≈30.7× (chained: 29.8 × 1.03) | 6,464 | **1.17×** (1.12–1.23) | ≈2.06× (chained: 1.76 × 1.17) | identical: both images match `rung2`, baseline 18 of 18 |
| 3 Top-level BVH ✅ 2 Nov | `rung3` | 348 | **3.18×** (2.98–3.32) | **≈98×** (chained: 29.8 × 1.03 × 3.18); ≥40× met | 7,399 | **0.88×** (0.75–0.98), slower | ≈1.81× (chained: 1.76 × 1.17 × 0.88) | noise only: the tree changes test order, so `ConstantMedium` draws its random numbers in a different set of cases; block z-test at 256/200 spp, no \|z\|>5, mean diff ≤0.02/255. Baseline 18 of 18 identical (no media there). Smoke slower: first blamed on the tree's interior boxes (a medium's boundary is hit over (−∞, ∞), where no box culls), but 3b took the tree off the smoke box and was still 0.94× rung 2b, so the tree explains at most part of it |
| 3b Tree only for ≥16 children ✅ 2 Nov | `rung3b` | 365 | 1.01× (0.97–1.04) | ≈93× (chained: 29.8 × 1.03 × 3.03, the direct 3b vs 2b ratio) | 6,746 | 1.00× (0.95–1.10) | ≈1.94× (chained: 1.76 × 1.17 × 0.94, direct vs 2b) | identical: both md5s match `rung2b` again (media sit at the root, under 16 children, so they're tested in list order); baseline 18 of 18; new `bounds_test` case checks tree vs scan and fails on a broken traversal. **Open:** smoke is 0.94× (0.90–0.99) rung 2b on identical work, so the new `HitChildren` code itself costs ~6% |
| 4 Box primitive ✅ 2 Nov | `rung4` | 325 | **1.05×** (1.02–1.09) | **116×** (98.9–142.9), direct vs `before` | 5,352 | **1.49×** (1.44–1.53) | **3.10×** (2.78–3.64), direct vs `before` | identical: both md5s match `rung3b` and `before` on every round; baseline 18 of 18; new `box_test` (box vs the six quads, from outside and as a medium asks from inside) fails on a flipped normal and on a dropped exit hit. A new `gr.box`, not a two-corner `nh_box` as planned, so the nine `nh_box` scenes keep their images. Benched through wrappers that run the older binaries on saved six-quad copies of the scenes, since they can't read `gr.box`. **Measured twice:** the first session gave 1.19× and 1.45× this rung, 111× and 2.87× (2.47–3.08) total, but its CSV rows were lost when `bench_ab.sh` was edited mid-run and truncated the file; the numbers here are the re-run, same evening. The two smoke totals straddle 3×, which is why 4b was needed to clear it |
| 4b Small-node scan ✅ 2 Nov | `rung4b` | 340 | 1.06× (0.99–1.13) | **106×** (89.0–129.7), direct vs `before`; ≥40× met | 4,853 | **1.03×** (1.00–1.05) | **3.14×** (3.06–3.22), direct vs `before`; **≥3× met** | identical: both md5s match `rung4` and `before` on every round; baseline 18 of 18; `ctest` 47 of 47. `HitChildren`'s small-node scan written as rung 2's plain loop again, the tree walk moved to its own function: the shared lambda was the ~6% rung 3b measured. An earlier run of this rung gave 1.01× and 1.04× (rows lost with rung 4's) |
| 5 The book's frame ✅ 3 Nov | `rung4b` (no code change) | **153,984** at the book's settings: 800², 1,000 spp, depth 40 (170,495 on a second render) | — | **≈98×** (96.3–99.4), direct vs `before` at 2 spp, 2 rounds ABBA: ≈4.2 h at 1,000 spp | — | | | `docs/images/next-week/nw10-01-final.png`, md5 `f79b7cb1…`, the same on a second render; at 2 spp the `before` and `rung4b` images are byte-identical |
| Target | | **≤ 730** | | **40×** | **≤ 4,300** | | **3×** | |

**The ladder**, each rung with its own check:

1. **Bounds.** `AABB Bounds() const` on `Primitive` and `SceneNode`, in
   the node's own space. A sphere is its box; a moving sphere is the union
   over the shutter; a quad is padded (restore `PadToMinimums`, removed as
   dead code on 28 October for exactly this use) so a flat face has
   thickness; a mesh is its BVH root; a medium is its boundary's; a node is
   its children's union carried through its matrix (all eight corners, not
   two). Check: a unit test per type fires random rays and asserts every
   hit point lies inside the bounds. No render changes.
2. **Cull before testing.** `HitChildren` slab-tests a child's bounds
   before calling its `IsHit`. Still linear, but a miss costs one box test
   instead of six quads and a matrix. Check: **all 18 baseline renders and
   both final scenes byte-identical**. A medium the ray's box misses would
   not have drawn from the `Rng` either, so even the smoke is unchanged.
3. **The top-level BVH.** A node with more than 8 children builds a BVH
   over their bounds, once, before the render. Generalise step 8's builder
   from triangles to bounds (the SAH split already works on per-item
   `AABB`s) rather than write a second one. Traversal visits the nearer
   child first and stops at the closest hit, as the mesh BVH does. Check:
   the 18 baselines still byte-identical. Scenes with media may differ by
   noise, because a medium tested in a new order draws different random
   numbers. For those, the mean colour must agree within 1%, and RMS
   against a 4,096-spp reference must be no worse at the same spp.
   *Built 2 November, simpler than planned:* a new median-split builder
   (not step 8's generalised), both children visited left first (not
   nearer first), a tree only at **16** children or more (3b; not 8). The
   SAH, nearer-first and the threshold are left to tune if a later rung
   needs them. With 3b both final scenes are byte-identical to rung 2b, so
   the noise check wasn't needed; rung 4 will need it.
4. **A box primitive.** `nh_box` takes two corners instead of one corner
   and a size, and the Lua `box()` uses it: one slab test instead of six
   quads. It replaces the 2,400 ground quads with 400 boxes, and each smoke
   boundary with one box. Check: the box against the six-quad version,
   same hits and normals on random rays, in a unit test; the two scenes
   statistically unchanged, as in rung 3. Lambertian and media only, as
   chapter 8 noted.
5. **The book's frame.** Remove the "slow on purpose" caps from
   `nw_final.lua`, render at the book's resolution and depth, and save it.
   *Done 3 November, with a switch instead:* `NW_FINAL_BOOK=1` sets 800²,
   1,000 spp and depth 40 and writes `nw_final_book.png`, so the default
   render, the benchmark every rung above was measured on, keeps its
   settings and its md5.

**The image**, `docs/images/next-week/nw10-01-final.png`: the book's
frame at its resolution and depth, at a tenth of its samples, so the walls
are still grainy (noise about 3× the book's). **154 s** at 20 threads, and
170 s on a second render with the same md5, as the laptop throttled. The
`before` binary, timed on the same frame at 2 spp in alternating rounds
with `rung4b`, ran 98× slower, so the frame would have taken about
**4.2 hours** before this ladder. The 2-spp images from both binaries are
byte-identical, so the ratio compares the same work.

**With threads counted, 3 November.** The targets hold threads at 20, so
only less work per ray counts toward them. Counting threads as well:
`before` and `rung4b` at 1 and 20 threads, two rounds in alternating order,
`nw_final` at 4 spp and `cornell_smoke` at 20 spp through `RT_SPP` (CSV
rows dated 3 November, not hashed):

| | `nw_final` | `cornell_smoke` |
|---|---|---|
| `before`, 1 thread → 20 | 60.3 s → 7.15 s, **8.4×** | 11.7 s → 1.34 s, **8.7×** |
| `rung4b`, 1 thread → 20 | 0.62 s → ~0.09 s, ~7× (8.1× at 16 spp) | 3.77 s → 0.42 s, **8.9×** |
| The ladder, both at 1 thread | **97×** | **3.1×** |
| **End to end:** `before` on 1 thread → `rung4b` on 20 | **≈670×** (577–777) | **27.6×** |

The two factors are independent: the ladder gives about the same ratio at
1 thread as at 20, and threads scale about the same before and after, so
they multiply (97 × 8.1 ≈ 790, inside the measured range). Threads were
already in `before`, so the ladder's own share is the ~100×, not the 670×.
The mesh BVH (step 8) adds nothing to either scene, since neither has a
mesh; the identity skip is inside the ladder's share. `rung4b` on 20
threads takes under 0.1 s at these settings, so its two runs (78 and
105 ms) are noisy. By the same factors, the book's frame would have taken
about 35 hours on one thread before (154 s × 98 × 8.4, an estimate),
against 154 s now.

#### The ladder on the two Cornell boxes (13 November)

Part 4 was narrowed on 13 November to the two Cornell boxes, the book's two
blocks (`cornell_blocks`) and the three vehicles (`cornell_vehicles`), so
every rung above was re-run on them, with step 8's mesh BVH and SAH in
front: 300² through their `_small` scenes, 20 threads, `bench_ab.sh`,
5 rounds, each step against the one before (`docs/data/nw10-speed.csv`
lines 303–626; `scripts/nw10_summary.py` names every session). From SAH on,
both builds in every session run with `BVH_SPLIT=sah`, so the last row is
every optimisation. Ratios are of time per sample: the blocks ran at
64 spp, the vehicles at 16 spp with their unoptimised side at 1 spp, since
a 16 spp frame of it runs ~300 s and loses clock ([§6](#6-how-measurements-are-taken)).
Every session's two images were byte-identical, SAH against the median
split and the linear scan against the tree included.

| Step | Labels | blocks this step | blocks total | vehicles this step | vehicles total |
|---|---|---|---|---|---|
| 1 → 20 threads, 12 Nov | `before-linear` | 9.37× (9.22–9.63) | — | 10.15× (9.49–10.64), 4 spp | — |
| Mesh BVH | `before-linear` → `before` | 1.01× (0.97–1.03), no meshes | 1.01× | **323×** (286–349) | 323× |
| SAH | → `before-sah` | 1.02× (1.00–1.03) | ≈1.02× | 1.06× (1.00–1.12), 5/5 | ≈342× |
| 2 Cull | → `rung2-sah` | **2.70×** (2.58–2.80) | ≈2.77× | **1.74×** (1.69–1.76) | ≈593× |
| 2b Identity skip | → `rung2b-sah` | **1.17×** (1.04–1.32) | ≈3.24× | 1.08× (1.00–1.22) | ≈638× |
| 3 Top-level BVH | → `rung3-sah` | **0.842×** (0.81–0.90), slower, 0/5 | ≈2.72× | 0.96× (0.82–1.08) | ≈612× |
| 3b Tree only for ≥16 children | → `rung3b-sah` | 1.09× (1.00–1.24) | ≈2.98× | 0.986× (0.91–1.12) | ≈604× |
| 4 Box primitive | → `rung4-sah` | 0.966× (0.90–1.00), 0/5 | ≈2.88× | 1.08× (0.99–1.22) | ≈650× |
| 4b Small-node scan | → `rung4b-sah` | 1.08× (1.02–1.22) | ≈3.12× | 0.999× (0.93–1.11) | ≈649× |
| All at once, direct | `before-linear` → `rung4b-sah` | | **3.10×** (2.67–3.57) | | **705×** (656–756) |

- All at once, per pass (one sample per pixel): the blocks 14.9 → 4.74 ms,
  19.7 M → 62.0 M rays/s; the vehicles 7.63 s → 10.6 ms, 41.0 k → 29.4 M
  rays/s. From one thread with no optimisations: ≈28× and more than
  6,000× (≈7,200× paired, ≈6,400× on medians across sessions).
- Neither scene has a node with 16 children (the blocks' root holds 8, the
  vehicles' 11), so from 3b on neither builds a top-level tree; neither
  calls `gr.box`. The top-level tree slowed the blocks as it slowed the
  smoke box (0.842×, 0 of 5 rounds faster); 3b and 4b give it back.
- Triangle tests per ray on the vehicles (counting runs, 1 spp): linear
  21,024; median tree 1.073; SAH 0.734 (−31.6%); nodes 8.64 → 6.65. The
  tree cut the tests ~19,600× and the time per sample 323×.
- Superseded, rows kept in the CSV: 12 November's 554× for the vehicles
  (4 spp, median split), and the 16 spp sessions' 1,027× and 1,995×, whose
  ~300 s unoptimised runs lost clock.
- `bench_ab.sh` now writes each run's own traversal mode to the CSV; it
  had written `iterative` for every row.
- Charts for part 4: `docs/images/bvh/speed-overlay.png` (each step's
  gain), `speed-times.png` (the measured time per pass) and
  `speed-threads.png` (the thread sweep, under [step 6](#step-6--multithreading-over-tiles)),
  drawn by `scripts/speed_overlay_figure.py`, `speed_times_figure.py` and
  `speed_threads_figure.py`.

#### Definition of done, Next Week 10

All five, measured, no partial credit:

1. **Correct.** All 18 baseline renders byte-identical, `ctest` green, and
   both final scenes statistically unchanged (mean colour within 1%, RMS
   against the 4,096-spp reference no worse at equal spp).
2. **The final scene ≥ 40× faster** at its current settings: 29.3 s →
   **≤ 0.73 s**.
3. **The smoke box ≥ 3× faster** at the book's settings: 12.95 s →
   **≤ 4.3 s**. (Its larger win is NEE's, in weeks 5–6.)

*Judged on the paired ratio, 1 November.* The before binary
(`build/raytracer-before.exe`, `cbb25e9`) and the after binary run
alternately in one session, and the speed-up is the geometric mean of the
per-round ratios. Absolute times are stated beside it but do not decide
pass or fail: the same binary measured 29.3 s on 29 October and 35.5 then
41.0 s on 1 November, with identical images, as the laptop throttled. The
millisecond targets above are those ratios applied to 29 October's times.

*Raised 1 November:* both targets doubled, from ≥ 20× and ≥ 1.5×. Every
time is at 20 threads, same spp, same image, so threads already sit in the
before-number and only less work per ray counts. Fewer samples (NEE,
stratification) is a different metric and does not count here. The
smoke box at 3× is the risky one: its cost is the media, and only rungs 2
and 4 touch that; if the ladder falls short, tiles (step 6) are next,
since static scanline bands leave threads idle on uneven rows.
4. **The book's final frame**: 800², depth 40, 1,000 spp, saved as
   `docs/images/next-week/nw10-01-final.png`, its time stated. Expected
   under 15 minutes; it would be about 5 hours today. **Met 3 November:
   154 s**; `before` measured 98× slower on the same frame, about
   4.2 hours.
5. **Recorded.** Every rung's before/after in `docs/data/nw10-speed.csv`,
   this section's numbers filled in, and the row copied into [Making it
   fast](#making-it-fast) as its rung 2, which ends **The Next Week**.
   **Met 3 November.**

If a target is missed, say so here with the measured number and the
reason, rather than loosening the target.

---

### Step 12 — Instancing + motion blur

| | |
|---|---|
| **Goal** | Transform-instanced geometry sharing one BVH; rays carrying time; transforms interpolated over the shutter interval; many instanced spheres with per-instance motion |
| **Done when** | An animated multi-frame sequence renders with correct blur |
| **Status** | 🔨 **Motion blur done 23 October:** *Ray Tracing: The Next Week* chapter 2, moving spheres, complete. Still to come, after 20 December (moved 29 October; the CSV animation went to [making it fast](#making-it-fast)): transforms interpolated over the shutter, and an animated sequence from a glTF scene |

If it is attempted, build the motion-blur half: time on the ray, transforms
interpolated across the shutter. The shared-BVH instancing path can wait.
Nothing in the blur work is blocked on it — scene-graph instancing already
works, and the two share a heading only because they were planned together.

*Where you stand:* **time is on the ray, and spheres move (23 October).**
`Ray` carries a time in the shutter interval [0, 1). A camera sample draws
it only when the scene has motion, so a still scene's random stream, and
its image, are unchanged: `scripts/baseline.sh --check` stayed identical
throughout. `Ray` has no setters: it is built whole, origin, direction and
time together, so every ray made from another -- a bounce, a shadow ray, the
same ray in a node's local space -- states the time it carries, and one that
forgot would not compile. The camera draws the time before the lens sample,
which reshuffled the noise of the one scene with both (the bouncing spheres:
mean colour unchanged to 0.02/255) and left every other image byte-identical.
`gr.nh_sphere` takes an optional end centre (`NonhierSphere::CentreAt`).
`assets/scenes/motion_blur.lua` shows it with shadows, and
`RTIOW_BOUNCE=1` on `rtiow_final.lua` is the book's bouncing spheres.

**The bug the wrong image caught:** shadow rays are built new, so they
started at time 0. The spheres blurred, but each cast a sharp shadow from
where it was when the shutter opened
(`docs/images/motion-blur/step12-wrong-shadow-at-time-0.png`; fixed in
`docs/images/motion-blur/step12-motion-blur.png`).

**Tests** (`render/motion`):
- *Energy:* a moving albedo-1 sphere still vanishes in the furnace.
- *Distance:* the pixels covered for the whole shutter are the overlap of
  the first and last positions, a lens predicted from the scene's geometry:
  1,034 px predicted, 1,057 rendered. Doubling the speed in `CentreAt`
  takes it to 24, and fails; the furnace test cannot see speed, and passed.

*(An area test -- the same mean coverage moving as still -- was dropped on
27 October when the suite was trimmed to its essentials: the distance test
checks the motion more sharply.)*

Still to come (after 20 December): transforms interpolated over the shutter, so
meshes and scene-graph nodes can move, not just `nh_sphere`s; then the
animated sequence. `assets/scenes/instance.lua` already reuses a shared
subtree under several parent transforms, so scene-graph instancing works,
and the animation pipeline exists — `assets/scenes/final_animation.lua`
drives 85 CSV keyframes through `gr.render`, and
`scripts/stitch_animation.sh` turns the frames into a video. The
shared-BVH instancing path can wait.

---

## 5. Deferred past the deadline

Steps 6, 7, 10 and 11 are out of scope for the first pass and are parked here so
the sequence above reads as the work actually queued. The renderer is
demonstrably weaker without them — this records what is being given up, not
that it does not matter.

### Making it fast

| | |
|---|---|
| **Goal** | Every speed-up the renderer can still take on the CPU, each measured on the same scenes. Part 4 of the series covers what is measured so far (step 8's BVH, rung 2's top-level BVH, threads); the rest gets a part of its own once built |
| **Done when** | Each rung has a before/after row in `docs/data/`, and the CSV animation renders with all of them on, its time per frame stated before and after |
| **Status** | ⏸ **After 20 December** (plan revised 1 November; it had been weeks 5–6). Rung 2 done 3 November, from Next Week 10. Part 4's outline and inputs set 3 November, in `ENGINEERING.md`; its numbers re-measured 13 November on the two Cornell boxes ([under Next Week 10](#the-ladder-on-the-two-cornell-boxes-13-november)) |

**What "fast" means here.** Time to a given noise level, not only rays per
second. A path tracer gets faster in two ways: each ray costs less (BVH,
tiles), or fewer rays are needed for the same image (stratified samples,
NEE, the denoiser). The second kind is where most of the remaining time is.
Noise is scored as RMS against a high-spp reference of the same scene.

**The scenes, fixed before rung 1:** *Next Week*'s final scene, the smoke
Cornell box, and one frame of the animation. Each rung is benched from its
own worktree, ~30 runs, mean and spread.

**The ladder**, each rung with its own check:

1. **Before-numbers.** Rays/sec and RMS at fixed spp, at 1 and 20 threads,
   for the three scenes, into `docs/data/fast.csv`. Nothing changes in the
   renderer.
2. **The top-level BVH**, from *Next Week* 10 (week 2). Already measured
   there; its row is copied, not re-derived. ✅ *Copied 3 November:*
   `nw_final` **106×** (89.0–129.7) and `cornell_smoke` **3.14×**
   (3.06–3.22) against `before`, paired, 20 threads, images byte-identical;
   the book's frame (800², 1,000 spp, depth 40) in 154 s, about 98× under
   `before`'s 4.2 hours.
3. **Tiles** (step 6). A tile queue replaces the scanline bands, and the
   `Rng` is seeded per pixel, not per thread. Check: the image is
   byte-identical at 1, 4 and 20 threads; scaling measured against the
   8.1× (`nw_final`) and 8.7× (`cornell_smoke`) at 20 threads, and the
   1.52× at 2, recorded 3 November under step 6; and on the two Cornell
   boxes, 8.85× and 7.79× at 20 and about 2× at 2 (13 November).
4. **Stratified pixel jitter and aperture** (§7 backlog). Check: the mean
   colour at high spp unchanged; RMS at fixed spp lower than rung 3.
5. **NEE** (step 10), with its existing criterion and design. Check: the
   Cornell box reaches rung 4's RMS in a fraction of the samples, with the
   same converged result; the furnace still flat.
6. **A denoiser**, Intel Open Image Denoise, the one Blender ships. It
   takes albedo and normal buffers beside the colour, so the renderer
   writes those first. Off by default, so the baseline stays identical.
   Check: denoised low-spp RMS against the reference, beside the noisy one
   at the same time budget. It is a prebuilt dependency, against the
   vendor-everything build; decide that at the rung, in writing.
7. **The animation.** Keyed in Blender and exported as CSV, the way
   `final_animation.lua` reads `ball_Control_frame_locations.csv`, then
   rendered here with every rung on and stitched with
   `scripts/stitch_animation.sh`. Check: the sequence renders; seconds per
   frame stated against rung 1.

*Optional, if a rung finishes early:* the BVH layout items in [After step 9:
rung D improvements](#after-step-9-rung-d-improvements), and adaptive
sampling (stop sampling a pixel once its variance estimate is low).

**Not here:** the GPU. The WebGPU viewer is the site's, and the Vulkan BVH
traversal stays in January. glTF stays step 7: the animation needs only
positions per frame, which the CSV already carries.

### Step 6 — Multithreading over tiles

| | |
|---|---|
| **Goal** | Tile-based job queue, per-thread RNG state (never share a generator), one shared accumulation buffer |
| **Done when** | Output is bit-identical to single-threaded at a fixed seed, and scaling across thread counts is measured. Expect it to be sublinear — find out why |
| **Cost of deferring** | 20 threads give 8.1× one thread on `nw_final` and 8.7× on `cornell_smoke` (re-measured 3 November, below), but 2 threads give only 1.52×, the band imbalance tiles fix; step 8's write-up and step 12's animation are render-time-bound |

*Where you stand:* per-thread `std::mt19937` seeded by thread index is done,
and `RT_THREADS` (6 October) makes thread-count sweeps possible from one
binary. Decomposition is still static scanline bands, which gives every thread
an equal number of *rows*, not an equal amount of *work*. Note that the image
currently depends on the thread count (RNG seeded by thread index), so the
"bit-identical to single-threaded" criterion needs seeding by pixel or tile
instead.

Part of "find out why" is already answered: 16 threads were once measured at
only **2.05×**. The dominant cause was memory bandwidth — every ray copied the
3.3 MB background — and that is fixed. **Re-measured 3 November**, `rung4b`
on `nw_final` at 16 spp (rows in `docs/data/nw10-speed.csv`):

| Threads | 1 | 2 | 4 | 8 | 12 | 14 | 20 |
|---|---|---|---|---|---|---|---|
| ms | 2,623 | 1,724 | 975 | 585 | 476 | 452 | ~325 |
| vs 1 thread | 1× | 1.52× | 2.69× | 4.48× | 5.51× | 5.80× | **8.1×** |

`cornell_smoke` at 20 spp: 3,862 ms on 1 thread, 938 on 6, 636 on 12 and
~445 on 20 (**8.7×**). **Re-measured 13 November on the two Cornell
boxes**, `rung4b`, each count paired against 20 threads, 3 rounds (CSV
lines 523–594; speed-up against 1 thread is two sessions' ratios, so "≈"):

| Threads | 1 | 2 | 4 | 8 | 12 | 14 | 20 |
|---|---|---|---|---|---|---|---|
| `cornell_blocks`, 64 spp | 1× | ≈2.10× | ≈3.76× | ≈5.71× | ≈6.97× | ≈7.88× | **8.85×** |
| `cornell_vehicles`, 16 spp | 1× | ≈1.81× | ≈3.45× | ≈5.09× | ≈5.35× | ≈6.67× | **7.79×** |

Two threads give about 2× on both, so the 1.52× is `nw_final`'s, not every
scene's. With no optimisations (`before-linear`, 12 November), 20 threads
gave 9.37× and 10.15×. Back to `nw_final`: what remains is band load
imbalance, which is exactly
what tiles fix: two threads on two performance cores should come close to
2×, and give 1.52× because one band of rows holds more of the work. Part of
the flattening further up is the hardware, not the bands: of the 20
threads, 12 are 6 performance cores sharing two threads each and 8 are
slower efficiency cores, and one thread alone runs at a higher clock, so
the ceiling is well under 20×.

### Step 7 — Triangle meshes + glTF

| | |
|---|---|
| **Goal** | glTF 2.0 through **cgltf**; triangle intersection (Möller–Trumbore); vertex normals with interpolation; transform hierarchies flattened to world space |
| **Done when** | A real model renders correctly, and its frame time is recorded. (Step 8 took its baseline from the OBJ path instead, so nothing downstream waits on this.) |
| **Why it matters** | **It makes Blender the scene editor** |

*Where you stand:* OBJ meshes work, `vt` included; the triangle test is the
textbook Cramer's rule formulation, and since step 9 it hands its beta/gamma
to the nearest hit, which interpolates the corners' UVs. The same weights
interpolate vertex normals. **Done 4 December:** glTF brings its geometry,
normals, materials, camera and point lights, flattened to world space. Still
missing: `vn` parsing, so OBJ meshes stay flat-shaded.

Blender exports glTF with meshes, cameras and transforms, and lights through
the `KHR_lights_punctual` extension. Once the renderer reads it, "add a mesh"
means dragging one in within Blender instead of writing Lua.

**Format and loader, decided 6 October: glTF 2.0, read with cgltf.**

- **Why glTF over OBJ.** OBJ is geometry only: no hierarchy, cameras or
  lights, and its `.mtl` materials are an ad-hoc relic. glTF carries
  transforms, cameras, lights, PBR materials, UVs, normals **and tangents** —
  the last is what normal maps need, and OBJ cannot store it. It is the
  Khronos interchange standard (the group behind Vulkan), and Blender's
  exporter for it is excellent.
- **`.glb` for assets, `.gltf` for reading.** `.glb` is binary glTF: the JSON,
  the buffers and the images in one file. Keep `.glb` files in
  `assets/models/`, and add `*.glb binary` to `.gitattributes` beside `*.obj`.
  Export a `.gltf` (JSON plus a separate `.bin`) when you need to see what
  Blender actually wrote.
- **Why cgltf over tinygltf.** cgltf is one C header (MIT) that parses both
  `.gltf` and `.glb` and decodes no images, which suits a repo that already
  vendors lodepng. tinygltf is C++ and pulls in a JSON library and
  `stb_image`. cgltf goes into `third_party/` beside glm, lodepng and Lua.
- **Not before the deadline.** Step 9 is scored on OBJ on purpose; glTF is
  this step. It is scheduled for 25 November to 8 December (below).

- **First milestone, before materials or lights:** export one cube and one
  camera from Blender, load them, render them. Check the camera by rendering
  the same framing in Blender. glTF is Y-up and Blender is Z-up, and the
  exporter converts between them by default, so an image that comes out
  rotated 90° is the conversion being applied twice or not at all.
- **Materials do not map one to one.** glTF carries PBR metallic-roughness;
  the renderer has Lambertian, Blinn-Phong, metal and dielectric. The loader
  needs a stated mapping (metallic → metal, transmission → dielectric,
  otherwise Lambertian from base colour), and that mapping is a decision worth
  writing down, not an import detail.
- **Lua stays for tests.** The furnace and every render test need exact,
  repeatable scenes in version control. glTF is for exploration scenes; see
  the open question at the end of §7.

#### Plan, 25 November -- 20 December

*Chosen 24 November; the schedule and the cut order are in `ENGINEERING.md`,
"Revised 24 November". The user writes the core of each piece and Claude
reviews it.*

**Decided with the plan: Lua stays the driver.** A `.glb` enters through a Lua
command, `gr.gltf`, which returns a node. A Lua scene can then mix a Blender
export with hand-placed geometry, and the tests stay in Lua. This settles the
open question at the end of §7.

**The reference comes from the same file.** Step 9's Cycles reference
(`scripts/make_blender_reference.py`) rebuilt each scene by hand from its
`.lua`. From G2 on, Blender renders the `.blend` that was exported, so the two
images can't drift apart. Reuse that script's pixel filter (a box one pixel
wide) and its tone map; drop the hand-built geometry.

**G0 — point lights fall off with distance (prerequisite).**

- **The gap.** Blender's point lights fall off as 1/r². Here, the shadow-ray
  loop in `src/render/integrator.cc` adds `light->colour` at every distance,
  and `Light::falloff` is parsed from Lua but never read.
- **The change.** Divide by `falloff[0] + falloff[1]*d + falloff[2]*d*d`,
  where `d` is the length of the unnormalised shadow direction. No new Lua
  syntax is needed.
- **The gate.** Today's falloff is (1, 0, 0), so the light is divided by
  exactly 1 and every float stays the same. The 18 baseline renders must come
  out byte-identical.
- **The test.** One light at distance d, then at 2d, with falloff (0, 0, 1):
  the shading is a quarter of what it was.
- **Retire** the "Light falloff" item in §7 when this lands.

**G1 — cgltf and a cube.**

- **Vendor.** `third_party/cgltf/cgltf.h`, a pinned release, with its MIT
  licence beside it. One `.cc` defines `CGLTF_IMPLEMENTATION`. Add `*.glb
  binary` to `.gitattributes`.
- **Load.** `gr.gltf(name, path)` reads every mesh primitive. Accept only
  `cgltf_primitive_type_triangles` and reject anything else by name.
  Positions and indices go into the existing `Mesh`, so each mesh gets its
  own BVH as it does today.
- **Flatten.** `cgltf_node_transform_world` gives each node's world matrix.
  Bake it into the positions at load time, so the per-ray graph walk sees one
  flat node.
- **Axes.** Keep the exporter's *+Y Up* option on, which is its default.
  Blender is Z-up, and the exporter converts. This renderer has no fixed up:
  the camera decides. So a `.glb`'s geometry and its camera (G2) must come
  from the same export.
- **The gate.** Export one cube from Blender twice: as `.glb`, and as OBJ
  with +Y up. In the same Lua scene and camera, `RT_VIEW=albedo` renders
  the two bit-identical, and `RT_VIEW=normal` differs only at a few edge
  pixels. **Met 1 December:** albedo identical, normal 6 channels apart.
- **Why not the shaded render.** The first gate, shaded within 1/255,
  failed at 19/255 in full-width bands. The OBJ rounds vertices to 6
  decimals, so at an edge one sample hits a different triangle. Each
  thread draws one random stream across its band of rows, so from that
  sample on, the rest of the band gets different noise. Same geometry,
  decorrelated noise. In the albedo and normal views a sample's colour is
  its first hit, with no bounces, so a diverging sample changes only its
  own pixel and the comparison sees geometry alone.

**G2 — the camera, the first milestone.**

- **Read it.** `gr.gltf_camera(path)` returns `eye, view, up, fovy` for
  `gr.render`.
- **Convert it.** A glTF camera looks down its local −Z with +Y up. So:
  - `eye` is the world matrix times (0, 0, 0, 1);
  - `view` is the world matrix times (0, 0, −1, 0);
  - `up` is the world matrix times (0, 1, 0, 0).
- **The field of view.** `yfov` is vertical and in radians. `gr.render`'s
  field of view is vertical too (`fovy`, `src/render/camera.h`), so only the
  unit changes. Blender's sensor fit decides which axis the lens measures,
  and the exporter turns that into `yfov`. Check a portrait frame as well as
  a landscape one.
- **The gate.** Render the cube at Blender's resolution, here and in Cycles.
  Threshold both into silhouettes and difference them. The edges must agree
  within a pixel. Show that as a figure; "looks right" isn't enough.
  **Met 4 December:** no pixel is more than one out, at 480 × 360 and at
  360 × 480 ([figure](images/gltf/g2-silhouette.png)).
- **Capture** the first wrong render before fixing it. The likely one is a
  scene turned 90° because the axis conversion ran twice or not at all.

**G3 — normals, base colour, materials and one real model.**

- **Normals.** Read the `NORMAL` accessor and interpolate it with the
  barycentric weights that the triangle test already hands to the hit
  (step 9). OBJ's `vn` can come along the same way, but it isn't required.
- **UVs.** `TEXCOORD_0` fills the UVs that step 9 already reads.
- **Base colour.** Read `pbr_metallic_roughness.base_color_factor`, and its
  texture when it has one. A `.glb` embeds its images as PNG or JPEG bytes:
  decode PNG from memory with lodepng. For JPEG, warn and fall back to the
  factor.
- **The material mapping, as a stated decision:**
  - `KHR_materials_transmission` above 0.5 → dielectric, with the index of
    refraction from `KHR_materials_ior` (default 1.5);
  - otherwise metallic above 0.5 → metal, with fuzz from roughness;
  - otherwise → Lambertian from base colour.
  - What's lost: roughness on non-metals, specular tint and sheen. Write that
    down in the loader and in the article.
- **The gate.** One real model (the drone is already credited) in a Blender
  scene. It renders smooth-shaded, its frame time is recorded, and its mean
  colour against Cycles is measured the way step 9's was. That meets this
  step's *Done when*. **Met 4 December** with `gltf_drone.lua` under a uniform
  sky: mean linear colour within 0.1% of Cycles, mean |difference| 0.95/255,
  and 4.6 s for 640 × 360 at 256 spp on 20 threads.
- **Self-hits, found by that comparison.** One wall of the drone came out
  dark. `origin + t * direction` had put some hit points under the triangle,
  and a bounce starts only 1e-6 clear of it, so it hit the same face again.
  glTF meshes now build the point from the triangle's corners. OBJ meshes
  still have the fault, because fixing them changes the baseline renders.

**G4 — Blender's lights.**

- **Point lights.** Each `KHR_lights_punctual` point light becomes a `Light`
  at its node's world position, with colour equal to `color × intensity` and
  falloff (0, 0, 1).
- **Spot and sun lights** are skipped with a warning. Both are after
  20 December. **Done 9 December**, pulled forward by the first real scene
  (see the add-on's B4).
- **Units.** Export with *Lighting Mode: Unitless*. The default, *Standard*,
  writes candela, which multiplies by the 683 lm/W luminous efficacy. Unitless
  should write watts / 4π, which is a point light's radiant intensity. Check
  this against Cycles rather than trusting it.
- **Soft shadows.** In Blender, set the light's radius to 0. Otherwise
  Cycles renders a small sphere light, with soft shadows that a point light
  here can't match.
- **Emissive materials.** `emissive_factor` × `KHR_materials_emissive_strength`
  goes to `GeometryNode::SetEmission`. A path finds such a mesh only by BSDF
  sampling: `SampledShapes` aims only at quads and spheres, so aiming at
  triangles is after 20 December.
- **The gate.** A scene lit by one point light: its mean brightness here is
  within 3% of Cycles. **Met 4 December:** within 0.1%, the drone again. So
  Unitless does write watts / 4π, and no extra factor is needed.

**After 20 December:**

- triangle emitters in `SampledShapes`;
- ~~spot and sun lights~~ (done 9 December);
- tangents and normal maps;
- textures for metallic-roughness and emission;
- animation from glTF (step 12).

### Step 10 — Emissive geometry + next event estimation

| | |
|---|---|
| **Goal** | Area lights, then explicit light sampling with shadow rays and area-to-solid-angle PDF conversion |
| **Done when** | A small bright light converges in a fraction of the samples it used to, with the same converged result. Graph both |

*Where you stand:* `Light` is a point-light struct — position, colour, and a
`falloff[3]` that is parsed from Lua and **never read by the shader**.

**Fixed 22 Sep, ahead of time: shadow rays used `MAX_T` as the far bound, so
geometry *behind* the light cast shadows.** It took a closed room to expose it.
The shadow ray's direction is `light->position - hit_point`, unnormalized, so
the light sits at `t = 1` and the bound has to be `1.0`; with `kMaxT` anything
past the light occludes it too. Outdoors there is rarely anything past a light,
which is why every existing scene rendered correctly and stayed byte-identical
after the fix. In `cornell_box.lua` the ceiling is always past a ceiling lamp,
so every surface shadowed itself and the frame came out black. The lesson is
not the one-line fix; it is that the scene set had no closed geometry in it
until then.

#### Design: emission moves from the material to the geometry

*Next Week* 7 makes a lamp a `DiffuseLight : Material`, as the book does:
`Emitted()` returns its colour, and `Sample()` writes `pdf = 0` so the path
ends. That is enough for BSDF sampling alone, because a lamp is only ever
found by hitting it. NEE has to find lamps from the light's side: pick a point
on one, then aim a shadow ray at it. A material cannot answer that question,
because it has no position, area or shape. PBRT (primitive = shape + material +
optional `AreaLight`), Mitsuba (shape = BSDF + optional emitter) and Cycles
(emissive triangles gathered into the light tree at sync) all split it the same
way. The plan here:

1. **A `Light` interface** with `PointLight` (today's struct), `AreaLight`
   (wraps a `Quad`, later a triangle) and, later, the `Environment`.
2. **Emission on the node.** `GeometryNode` gets an optional emitter, set from
   Lua with something like `quad:set_emission{ ... }`. Scene load collects
   every emissive node into the light list.
3. **Sampling a shape.** `Quad` gains `Area()`, `SampleToward(origin, rng)` and
   `Pdf(origin, direction)`, which converts the area pdf to solid angle.
4. **One-sided emission.** `Quad` flips its normal toward the ray, so
   `HitRecord` needs a front-face flag before a lamp can emit from one side.
5. **`Material` is a BSDF again.** A lamp's surface gets an ordinary BSDF
   (black Lambertian), so `DiffuseLight` and its four stub overrides of
   `Eval`/`Pdf`/`Sample`/`Albedo` are deleted. Those methods stay pure
   virtual: every material after this is a real BSDF, and a missing override
   should be a compile error, not a silent black lobe.

Step 11 adds one method to this: `Light::Pdf(from, dir)`.

**Built so far (8 November):** 3 and 4. Lamps are still found by material, not
by emission on the node: `CollectEmitters` lists the quads with a
`DiffuseLight`, baked into world space with `Quad::Transformed`, because a
path's hit points are in world space and an affine map keeps a uniform point
uniform. `RT_LIGHT_ONLY=1` is the book's first step: every non-specular bounce
aims at those quads. A direction that misses every lamp is never taken, so most
indirect light goes missing. It is a check on the pdf and not a way to render;
the mixture density replaces it.

**Built 9 November:** the mixture density replaced it, and the switch is now
`RT_MIXTURE=1`. Half of each non-specular bounce aims at the lamps, half goes
where the material sends it, and the density is always the mixture's. The
furnace now has a lamp (`FURNACE_LAMP=1`): a closed box of lamp faces at the
sky's radiance, so it shows its lit side from every direction. With BSDF
sampling the frame is exactly flat; with the mixture the mean holds.

**The exit, measured 9 November.** `cornell_blocks.lua` at its own settings
(600², depth 50, 20 threads), with `RT_SPP` at 16, 64, 256 and 1,024 and both
samplers at 8,192 as references. The output is linear (`srgb = false`), so a
pixel's byte is an unbiased estimate and differences between images are pure
noise. Each sampler is scored against its own reference, so the reference's
noise subtracts out exactly: `MSE = var/n + var/8192 + 1/6`.

| spp | BSDF per-sample variance | BSDF time | Mixture per-sample variance | Mixture time | Ratio |
|---|---|---|---|---|---|
| 16 | 35,309 | 0.51 s | 7,246 | 0.35 s | 4.87× |
| 64 | 40,935 | 1.66 s | 8,276 | 1.12 s | 4.95× |
| 256 | 40,946 | 6.51 s | 8,115 | 4.32 s | 5.05× |
| 1,024 | 40,872 | 29.04 s | 8,158 | 19.93 s | 5.01× |

Variance is in linear bytes². Both columns are flat from 64 up, which is 1/n
convergence; a biased sampler would climb. At 16 a few pixels clip at 255,
which caps the variance. The mixture has **5.0×** less variance per sample, and
a sample costs **0.63×** as much (20.3 ms against 32.2 ms at 8,192), because
half its bounces aim at the lamp and a path that reaches the lamp ends. That
makes it **8.0× more efficient at equal time**.

The same result: the two references differ by +0.0034 bytes on average
(0.9 standard errors, 0.017% of the image mean). Their mean squared difference
is 6.12 against 6.15 predicted from the two variances alone, and the
ceiling, floor and back wall each agree within 1 standard error.

**Measure in linear, not sRGB.** The same run with sRGB output put the
mixture's reference 0.12 bytes brighter, at 17 standard errors. The cause is
the encoding curve, not the sampler: it is concave, so encoding a noisy pixel
pulls its average down, and the noisier BSDF reference is pulled down further.
Taylor's second-order term predicts −0.6·Var/y per pixel, a gap of about
+0.13 bytes. sRGB also exaggerated the gain, giving a 9.3× variance ratio.
The 256-spp comparison is
[`rotyl10-01-bsdf-vs-mixture.png`](images/rest-of-your-life/rotyl10-01-bsdf-vs-mixture.png).

**Chapter 12, built 9 November.** The book's last changes, except what was
already here: its `skip_pdf` is `IsSpecular()`, its list of light densities is
`ShapeDensity`, and its `scatter_record` is `Eval`/`Pdf`/`Sample`.

- **A sphere can be aimed at.** `NonhierSphere::SampleToward` draws uniformly
  over the cone the sphere fills, and `Pdf` is `1 / (2π(1 − cos θ_max))`
  inside it, or `1 / 4π` from inside the sphere. `1 − cos θ_max` is
  `x / (1 + √(1 − x))` with `x = r²/d²`; the subtraction keeps about four
  digits at `r/d = 1e-6`. A lamp ball is aimed at automatically. A moving
  sphere, or one stretched into an ellipsoid, is skipped with a warning.
- **A shape that gives off nothing can be aimed at.** `node:set_sampled(true)`
  adds it to the list, as the book does with its glass ball. The list became
  `SampledShapes` (quads and spheres), collected by `CollectSampledShapes`.
- **The NaN guard, done this project's way.** The book zeroes a NaN pixel at
  write-out. Here `Framebuffer::Add` refuses a NaN or infinite sample, the
  band counts it, and the render warns with the total. No scene tried so far
  produces one.
- **Tests:** `sphere_test` (closed forms, the inside case, sampling agreement,
  every drawn direction hitting the sphere, the small far sphere, the
  transforms), `framebuffer_test`, three new `emitter_test` cases, and two
  render tests (a ball lamp lights the same; aiming at glass moves the noise,
  not the mean). Nine planted bugs were each caught, most by more than one
  test. The quad tests' sampling helper moved to
  `tests/support/shape_sampling.h` so both shapes use it.
- **Unchanged where it should be:** the 18-render baseline is identical. Of the
  18 lamp renders (nine scenes, with and without the mixture), 16 match the
  binary from before byte for byte. The two that moved are `simple_light` and
  `diffuse_light` with the mixture on: their lamps are balls, now aimed at.

The scenes are `cornell_rotyl.lua` (`ROTYL_SCENE=aluminum` or `glass`,
`ROTYL_SAMPLE_GLASS=1`), rendered with `RT_MIXTURE=1` at 1,000 spp:
[aluminium block](images/rest-of-your-life/rotyl12-01-cornell-aluminum.png),
[glass ball](images/rest-of-your-life/rotyl12-02-cornell-glass.png),
[glass ball, sampled](images/rest-of-your-life/rotyl12-03-cornell-glass-sampled.png).
The mirror block's faces are black, and correctly so: turned only 15°, they
reflect camera rays back out of the open front of the box, into the black
background.

**Aiming at the glass did not pay here.** Measured as above (linear output, 64
and 256 spp against a 4,096-spp reference of each): over the caustic under the
ball, the per-sample variance fell 1.20–1.29×, and over the whole frame only
1.07×. But a sample cost 1.34× as much (32.8 ms against 24.5 ms), because aimed
paths go into the glass and bounce through it, and half of the aiming moves
from the lamp to the ball. That is about 0.93× at equal time on the caustic
and 0.8× overall. The means agree (+0.0036 bytes, 0.8 standard errors). A
shape on the list has to pay for its own cost. The ball is a uniform cone of
directions, not the directions that reach the lamp through it, so most aimed
paths miss the lamp.

**Quantising hides small differences at low sample counts.** At 256 spp the
ball-lamp test shows the mixture 0.46% darker than bouncing. At 4,096 spp the
two agree within 0.05%. Truncating to a byte keeps the rare bright sample in a
dark, noisy pixel but rounds a smooth one down, so the noisier image reads
brighter.

**Also built 9 November: 5, and the part of 2 it needs.** Emission is on the
node: `GeometryNode::SetEmission`, set from Lua with
`lamp:set_emission{ radiance = ... }`, and handed to the hit, which answers
`Emitted()` from its front face only. A lamp's material is a black
`gr.lambertian`, `DiffuseLight` and `gr.diffuse_light` are gone, and
`CollectEmitters` lists the quads whose node emits. A black Lambertian's
`Sample` writes a zero pdf without drawing, so a path still ends at a lamp
where it did. All 18 lamp renders (nine scenes, with and without
`RT_MIXTURE`) kept their hashes, except where a surface is black without being
a lamp: the Perlin bands in `simple_light` and `nw_final`, where `sinf` returns
exactly −1, and the black ball in `light_sampling`. There the path now ends a
bounce early. Its radiance is unchanged, because everything after a black
bounce is multiplied by zero, but the later samples get different random
numbers. Limiting the early end to constant colours brought back every old
hash. Still to come: 1, the `Light` interface, and collecting lamps at scene
load rather than per render.

### Step 11 — Multiple importance sampling

| | |
|---|---|
| **Goal** | Combine BSDF and light sampling with the power heuristic |
| **Done when** | The furnace test still passes, and rough metal under a large area light shows no fireflies or dark bands |
| **Now** | **Exit met 9 November**: 8.0× at equal time, measured under step 10. The plan was 9–15 November, by hand: the book's mixture density, a coin flip between the two samplers with `pdf = 0.5 * light + 0.5 * material`. The plain furnace has no quad light, so the mixture never runs in it and a flat frame proves nothing. This needs a furnace with a lamp at the environment's radiance: a closed box of faces turned outward, because a lamp emits from one side and two faces back to back leave a dark rim between them. The power heuristic isn't part of this week's exit |

*Where you stand:* depends entirely on steps 3 and 10.

When a BSDF-sampled ray hits an emitter, the MIS weight needs the pdf that
*light* sampling would have given that point. That is `Light::Pdf(from, dir)`,
the light-side twin of `Material::Pdf`. It can only live on an object that
knows its own area, which is why step 10 moves emission onto the geometry.

### Authoring and viewing tools

Not a staircase step: none of these changes what the renderer computes. They
make scenes quicker to build and parameters quicker to try, and they solve two
separate problems:

- **Building scenes** — meshes, camera, lights. Blender already does this well.
- **Tweaking render settings and seeing the result** — spp, bounce depth,
  sampler choice. That needs a live window with controls, which Blender does
  not provide for this renderer.

Cheapest first:

0. **Blender → OBJ, today, no code.** The OBJ loader in `src/geometry/mesh.cc`
   reads positions, fans polygons into triangles and ignores `vt`/`vn`, so a
   Blender OBJ export drops straight into `gr.mesh`, the way `cornell_box.lua`
   places its three models. Camera, lights and materials stay in Lua. Tick
   *Triangulate faces* on export: the fan is only correct for convex polygons.
1. **Watch-and-re-render** (an hour or two). Re-run the renderer at low
   resolution and spp whenever a scene file is saved — a script around the
   CLI, no renderer change. Watch the whole `assets/scenes/` directory, not one
   file, because scenes pull in other files. Its usefulness scales with render
   time, which is one more reason step 8 came first.
2. **Blender → glTF as the scene editor** (a weekend). This is step 7.
3. **A Blender render-engine add-on** (bigger). A Python class registered
   through `bpy.types.RenderEngine` appears in Blender's render dropdown next
   to Cycles and Eevee. On F12 it exports the scene, runs this renderer on it
   and shows the result inside Blender, which is how external engines like
   LuxCore plug in. It depends on 2: the add-on hands over a glTF file. A
   strong portfolio piece for creator-tools roles, but only once 2 works.
   **Scheduled 9--17 December;** the plan is [below](#blender-render-engine-add-on).
4. **A GLFW + Dear ImGui viewer** (a weekend or two). A window that shows the
   image refining as samples accumulate, with sliders for the parameters.
   Useful for debugging samplers; it is not a mesh editor. The accumulation it
   needs already exists (`Framebuffer`, and the snapshots are this same idea
   written to disk). Build it as a **separate target**: §8 records the GL stack
   being removed so that the renderer and its tests build without it, and a
   viewer should not bring it back into either.

**Order:** 0 whenever it helps, 1 once re-running by hand gets tedious, 2 as
step 7, then 3. Do 4 once parameter-tweaking is frequent enough to justify it.

### Blender render-engine add-on

| | |
|---|---|
| **Goal** | This renderer listed in Blender's Render Engine dropdown, rendering the open scene on F12 and showing it inside Blender |
| **Done when** | F12 on a Blender scene shows this renderer's image, the same one the command line gives; Ctrl+F12 renders a short animation; Esc cancels |
| **Why it matters** | Creative-tools renderer teams value DCC (digital content creation) plugin work. Maxon's Redshift for Archviz posting asked for DCC/CAD plugin experience |
| **Status** | ✅ **v1 built 9 December**, B0--B4 below. Still and F12 re-checked in Blender 5.0 on 31 December, both pixel-exact, and the 24-frame animation; Esc last checked 8 December |

*Chosen 11 November as what "Blender connection" means: more than using
Blender to edit scenes. The add-on hands the renderer a `.glb`, so it comes
after step 7's G1--G3.* It lives in `blender/raytracer_engine/__init__.py`.
It's a legacy add-on with `bl_info`, installed in Blender 5.0 through *Install
from Disk*; an extension manifest can come later. The user writes `render()`,
and Claude reviews it.

**B0 — float output.**

- **Why.** Blender wants linear float pixels. Today the renderer writes only
  8-bit PNG, which clips a lamp's radiance of 15 to 1 before Blender's view
  transform ever sees it.
- **The change.** `Image::SavePfm`, picked when the output name ends in
  `.pfm`. PFM is the smallest float format:
  - a three-line header, `PF`, `width height`, and `-1.0` (negative means
    little-endian);
  - then raw linear RGB floats, with no tone map;
  - rows stored from the bottom up, which is the order Blender wants.
- **The gate.** Read the PFM with numpy and sRGB-encode it. It matches the
  same render's PNG within 1/255. **Met 8 December:** a `.pfm` output also
  writes the PNG beside it, and `scripts/check_pfm.py` on `cornell_quads.lua`
  (200 × 200, 64 spp) gives 0.5/255 at most, with the lamp reading 15.0.

**B1 — the plumbing.**

- **The engine.** `class RaytracerEngine(bpy.types.RenderEngine)`, with
  `bl_idname = "RAYTRACER"`. Its `render(self, depsgraph)` does three things:
  - reads the size: `resolution_x` and `resolution_y`, times
    `resolution_percentage / 100`;
  - calls `begin_result`;
  - fills the Combined pass with one RGBA colour, then calls `end_result`.
- **The gate.** The engine appears in the dropdown, and F12 shows the colour.
  **Met 8 December**, folded into B2: the engine registers, and the format and
  lens panels list it. The flat colour was skipped, since B2's image replaces
  it.
- **The trap: hidden panels.** A custom engine hides most of the Properties
  panels. Add `"RAYTRACER"` to the `COMPAT_ENGINES` of the panels it needs:
  output dimensions, camera and light.

**B2 — the handoff through files.**

- **On F12:**
  1. Export the scene to a temporary `.glb` with cameras and lights on, *+Y
     Up* and *Lighting Mode: Unitless* (step 7, G4).
  2. Write a three-line Lua driver: `gr.gltf`, `gr.gltf_camera`, and
     `gr.render` to a `.pfm`.
  3. Run `build/raytracer` on the driver with `subprocess`.
  4. Read the PFM with numpy, which ships with Blender, and add alpha 1. Its
     rows are already bottom-up, so assign it straight to the Combined pass.
- **The renderer's path** is an add-on preference (`AddonPreferences`, with a
  file-path property), not a hard-coded path.
- **The gate.** F12 on step 7's G3 scene gives the same pixels as the PFM from
  the command line. **Met 8 December** (`scripts/check_blender_addon.py`,
  modes `still` and `f12`): Blender's pixels equal the renderer's PFM
  exactly, both headless and from F12 in Blender's window. The kept driver,
  run from the command line, writes the same PFM byte for byte, and the scene
  after its trip through Blender matches `gltf_drone.lua`'s mean colour
  within 0.01%.
- **The trap: threads.** F12 calls `render()` off the main thread, and
  `bpy.ops` exporters may not be safe there. Try it first. If it fails,
  export from a `render_pre` handler, or read the depsgraph and write the
  file directly. **It failed:** on the render thread `bpy.context` has no
  `active_object`, and the glTF exporter stops on that. Headless rendering
  hides it, because with `-b` `render()` runs on the main thread. The fix
  queues the export for a timer on the main thread and waits for it, still
  checking Esc.

**B3 — Blender's settings.**

- **Samples:** a scene property, shown in the engine's own panel and passed
  to the renderer as `RT_SPP`.
- **Progress:** read the renderer's progress output while the subprocess
  runs, and feed it to `update_progress`.
- **Cancel:** poll `test_break()`, and terminate the subprocess when it's
  true.
- **Animation:** Ctrl+F12 calls `render()` once a frame. Each call exports the
  current frame, so an animation renders through Blender's own frame loop.
- **The gate.** A turntable of about 24 frames at a small size renders through
  Ctrl+F12, and Esc stops a frame within a second. **Met 8 December**
  (modes `anim` and `esc`): 24 frames at 160 × 90, each different from the
  one before, and frame 13 equal to a still rendered at frame 13. A real Esc
  stopped a 4,096-sample render in 0.20 s, and the renderer's process with
  it. The exporter poses animated objects at frame 0 unless
  `export_current_frame` is on, so every frame first came out the same.
  Samples go in as `RT_SPP`; the max bounces and the World's plain colour
  (as the ambient term) travel too.

**B4 — every Blender light, 9 December.** The Heartless scene came out dark:
its spot light was skipped by the loader, and its area light never reached the
file, because `KHR_lights_punctual` has no area lights. A successful render
also hid the loader's warnings.

- **One shadow ray per light, whatever its kind.** `SampleLight` returns the
  direction to the light, how far a shadow ray must reach, and the light
  arriving. Point lights take the same arithmetic as before: three scenes
  render byte-identical.
- **Spot and sun from glTF.** A light shines down its node's world −Z. A
  spot fades as glTF specifies, linear in the cosine between the cones and
  then squared. A sun has no falloff and a shadow ray with no far bound.
- **Area lights through the driver.** The add-on reads them from the
  depsgraph and writes `gr.area_light(corner, u, v, radiance)`. They have no
  geometry, so the camera doesn't see them and they cast no shadow, as in
  Blender. A disk or ellipse becomes the rectangle of the same area.
- **Warnings.** After a successful render, each `WARN` line the renderer logs
  is reported in Blender.
- **The gate.** One light over a white diffuse floor, against Cycles, five
  patches each. Point, sun, on-axis spot, rectangle and disk area lights all
  match within 0.4%. Area radiance is power / (π × area): the first guess,
  / (4π × area), was exactly 4× dark. A spot with blend above 0 differs at
  its edge. The exporter writes the inner cone as outer × (1 − blend), as an
  angle, and Cycles fades with a smoothstep instead, so glTF can't carry
  Blender's edge exactly.

**After 20 December:**

- translating the Principled BSDF beyond glTF's mapping;
- viewport rendering (`view_update` and `view_draw`);
- tiles streamed into Blender as they finish;
- calling the renderer in-process instead of as a subprocess.

### A tool for creatives (idea, 2 November)

A product for artists, not for this renderer's own authoring. The reference is
[abystract.com](https://abystract.com). A second reference, noted 6 November, is
[kadriser.com](https://kadriser.com): a viewer for images, video, 3D, volumes
and scientific data. Listed here, not started. Answer these by the 4 December
check-in, which chooses what fills 7–20 December:

1. Look at what abystract.com does and who uses it, and write down the one
   thing a creative would come back for.
2. Decide what this renderer adds to that idea that a generic tool can't (a
   physically based look, the volumes, the textures), or whether it stands
   apart from the renderer entirely.
3. Then size it against the plan in `ENGINEERING.md` and the 20 December
   deadline, the same way the portfolio site below was sized.

### Portfolio site

| | |
|---|---|
| **Goal** | A graphics portfolio site whose front page *is* a demo: the Stanford dragon, 871k triangles, interactive in the browser through WebGPU, above the measured results, the projects and the writing |
| **Done when** | Live on GitHub Pages; the dragon holds 60 fps on the development laptop with orbit, zoom and click-to-pick; a browser without WebGPU gets a static render instead of an error; every third-party asset is credited; the README and dev.to profile link to it |
| **Status** | ✅ **v1 live 10 November**, ahead of its 23 November slot (`ENGINEERING.md`, "Revised 9 November"). Its own repo, `ibukunsanni.github.io` (Vite and plain TypeScript), is on GitHub Pages with pieces 1 to 5: the triangle, the dragon, the stained-glass stage, picking, the no-WebGPU fallback and the written pages (commit `d5ce99b`). Its own `docs/ENGINEERING.md` holds the measurements |
| **Not before** | The Landmark application. The repo already shows the work; the site makes the interview stronger, so it must not delay applying |

**Why it is here.** Not a staircase step: it changes nothing the renderer
computes. It is here because the role in view (Landmark, geoscience
visualization) asks for WebGL/WebGPU, TypeScript, millions of primitives at
interactive rates, picking and navigation, and browser profiling, and this
project shows none of that yet. A portfolio site built around a live viewer
closes that gap and is a proper graphics portfolio at the same time.

**Separate repository.** `ibukunsanni.github.io`, not this repo: the site has
its own build (TypeScript, Vite), its own deploys, and will outlive this
project. It links here; this repo links back from the README.

**The pages, v1 (inside the two weeks):**

1. **Home.** The dragon viewer as the hero, one line on who you are, and
   three result cards: the Cycles match (0.02/255, the SMG gun), the furnace, the BVH
   (304×), each linking to its post.
2. **Raytracer.** The project page: what it is, the measured results, a small
   gallery of renders with their credits, and links to the repo and the
   posts.
3. **Writing.** The dev.to posts, newest first.
4. **About.** Résumé (PDF), contact, links.

**The viewer, piece by piece**, each with a check, in the staircase's style:

| # | Piece | Check |
|---|---|---|
| 1 | WebGPU device, a triangle on screen, Vite + TypeScript, deployed to Pages | Live URL shows it |
| 2 | Load the dragon (converted once to a binary vertex/index file), draw it lit, orbit and zoom | 871k triangles at 60 fps; frame time on screen |
| 2b | The stage: the dragon on a procedural stained-glass platform in a dark void — Voronoi panes, dark leading between them, light glowing through — all in WGSL | Still 60 fps with the platform in; no texture files, the glass is computed |
| 3 | Picking: a click casts a ray against a BVH over the dragon, on the CPU in TypeScript | The picked point is marked where the cursor was; pick time on screen |
| 4 | Fallback: no WebGPU, show a pre-rendered image from this renderer | Tested with WebGPU disabled |
| 5 | Pages 2-4, written content, credits | Every link resolves; every asset credited |

**Tech.** Raw WebGPU and WGSL in TypeScript, built with Vite: the job asks for
shaders and GPU programming concepts, and a framework would hide them. The
concepts carry over to the Vulkan compute plan. Three.js only if v2 wants
effects.

**Look and feel, decided 22 October.** Two influences, kept apart:

- **The layout from [carlosmatecki.com](https://www.carlosmatecki.com/):** a
  one-line identity, a short core-stack list, project cards that link to code
  and measured results, an honest experience timeline. Calm and text-first;
  evidence over claims, which is this project's habit already.
- **The mood from Kingdom Hearts' "Dive to the Heart":** a dark void, the
  dragon on a glowing stained-glass platform, soft light, a slow descending
  camera. The hero carries it; the rest of the site stays clean. **Mood only,
  never the property:** no logos, characters, keyblades, music, menu art or
  the KH font, and `assets/models/keyblade.obj` stays out of anything public.
  It must read as a rendering demo to someone who has never played the game.

**Guardrails.** Two weeks, then ship what works. No custom scroll animations,
page transitions or font work until the viewer is at 60 fps and live.

**Licences.** The Stanford repository allows the models to be redistributed
for free and images of them to be published in scholarly work; it asks for
acknowledgment. Credit the Stanford Computer Graphics Laboratory on the page
that shows the dragon, and read the repository's full terms before going
live.

**v2, later, only when v1 is live:** first the desert terrain below, then
per-post pages, a gallery of renders, the bunny beside the dragon, a WebGPU
compute pass (the BVH traversal on the GPU, ahead of the Vulkan port).

#### v2, first: the desert terrain

*Decided 30 October.* The dragon proves one big mesh at 60 fps. It does not
prove what the Landmark posting is mostly about: **a dataset larger than
memory**, drawn at interactive rates through level of detail (LOD),
streamed in pieces, culled, and picked. A real desert does, from open
elevation data: a dune field of tens of millions of height samples.

- **Why a desert.** One terrain covers LOD, streaming, raster data and
  picking at once. A heightmap surface is the same kind of object as the
  rock-layer surfaces geoscience viewers draw, and raster data is on the
  posting's "preferred" list. Real data, not generated: gaps, bad values
  and odd formats are part of the skill being shown.
- **Why not a game's map.** Recreating Spider-Man's city or Dune's world
  copies someone else's property and reads as fan art. Same rule as the
  Kingdom Hearts mood: **the look of Dune, never its property.** A low sun,
  warm sand, haze; no names, logos or assets.
- **It builds on this repo's BVH work.** A terrain quadtree is the same idea
  as Next Week 10's tree: bounds per node, skip nodes the camera cannot see
  (frustum culling, the slab test turned into a plane test), refine only
  where needed, and pick with a ray down the tree.

**Not before:** v1 is live. **Scheduled 1 November:** weeks 5--6 (16--29
November), two weeks, then ship what works.

**The pieces**, each with a check:

| # | Piece | Check |
|---|---|---|
| 0 | **The data.** Choose a real dune field from an open elevation model (for example Copernicus GLO-30, SRTM or USGS 3DEP); **read its licence before downloading anything**, and record the source, resolution and licence | The licence permits public display with credit, written down beside the data |
| 1 | **Tiles, offline.** A Python script cuts the elevation raster into a quadtree pyramid of fixed-size tiles (e.g. 256² heights), each level half the resolution of the one below, as binary files Pages can serve. Missing samples (nodata) are filled and counted, not hidden | The pyramid rebuilds from the raw file in one command; nodata count logged; total size stated |
| 2 | **One tile drawn.** A grid mesh displaced by the height texture in WGSL, lit, orbit and zoom | One tile at 60 fps; heights match the raw data at five sampled points |
| 3 | **Quadtree LOD.** Each frame, refine nodes whose screen-space error is above a pixel threshold; coarse far away, fine near | Triangle count stays flat as the terrain grows; error threshold adjustable on screen |
| 4 | **No cracks.** Neighbouring tiles at different levels leave gaps; close them with skirts first (simplest), stitching later only if skirts show | No visible holes from any camera angle, checked with a flat-colour debug view |
| 5 | **Frustum culling.** Skip nodes whose bounds are outside the view, before refining | Nodes drawn vs nodes in view shown on screen; turning away drops the count |
| 6 | **Streaming.** Tiles are fetched on demand, nearest first, into a fixed-size cache that evicts the least recently used | Memory stays under the cap while flying across the whole field; first frame needs only the root tiles |
| 7 | **Picking.** A click casts a ray down the quadtree against the heights, CPU side in TypeScript | Returns latitude, longitude and elevation, marked on the terrain; pick time on screen |
| 8 | **The look.** Sand shading, low sun, distance haze, all in WGSL, no texture files | Still 60 fps with it on |
| 9 | **The numbers.** An overlay with frame time, GPU time (timestamp queries), tiles resident, MB downloaded; the same flight path with LOD and culling off, then on | A before/after table on the page, recorded with browser, GPU and resolution |

**Definition of done**, all of it measured, no partial credit:

1. **Real and credited.** A real dune field from open data, its licence
   checked before use and its source credited on the page.
2. **Larger than memory, still smooth.** The full dataset is never loaded
   at once, and a scripted flight across the whole field holds **60 fps**
   on the development laptop with the GPU-memory cache under its stated cap.
3. **Correct.** No cracks from any angle; heights match the raw data at
   sampled points; picking returns the right elevation within one sample.
4. **Measured.** The before/after table for the same flight (LOD and
   culling off vs on): frame time, triangles drawn, MB downloaded.
5. **Live.** On the site beside the dragon, with the same no-WebGPU
   fallback (a pre-rendered image) and a link to the tile script.

If 60 fps is missed, record the measured number and what dominates it
(CPU refinement, upload, or GPU) instead of lowering the target.

---

## 6. How measurements are taken

The rules every number in this file follows, each learned from a number that
was wrong without it:

| Rule | Why | Learned from |
|---|---|---|
| **Compare only same-day numbers**, or re-take the "before" alongside the "after" | The machine drifts: the same binary moved ~7% between 13 and 22 Sep | Step 8 before-numbers |
| **Interleave and rotate** configurations within each round | Fixed order biased the second run ~6% slow | Step 8 bench |
| **Prefer deterministic counts** to wall-clock where possible | A 9% change was invisible in a ±12% timing spread but exact in the counter | Step 8 shadow-ray guard |
| **Time with counting off; count in a separate run** | Counting cost 17–20% | `RT_STATS` |
| **Byte-identical output is the pass condition for refactors** | Any difference means the change did more than it claimed | Step 8 guard, step 5 aperture split |
| **Compare hashes only within one toolchain and one thread count** | GCC and MSVC differ on 0.154% of pixels; the RNG is seeded by thread index | Step 0, `RT_THREADS` |
| **Separate fixed per-frame cost from per-ray cost** before comparing at low spp | 42% of a 1 spp frame was a texture decode | Step 8 profile |
| **Expect the laptop to throttle; never compare early rounds with late ones** | Round times rose ~40% over the first ten rounds of a 30-round run, then levelled. Rotation spreads it evenly; the median resists it | Step 8 rung E |
| **Keep every timed run to seconds; when one side is slow, run it at fewer spp and compare time per sample** | A 20-thread run of minutes outlasts the laptop's turbo power: the unoptimised vehicles took 18.7 s per sample at 16 spp (~300 s a frame) and 6.7 s at 1 spp, so paired sessions gave 1,027× and 1,995× where time per sample gives 323× and 705×. Pairing can't cancel it: the slowdown follows how long a run lasts, not when it runs | Part 4 re-run, 13 Nov |
| **Write the prediction down before measuring** | Several predictions here were wrong, and that was the finding | Steps 4, 5, 8 |
| **Record scene, resolution, spp and thread count** with every number | A rays/sec figure without them is not comparable to anything | Below |

### The original baselines (13 September, superseded)

Kept because their two corrections still stand. The current "before" table is
in step 8.

Release build, MinGW GCC, 20 hardware threads, 1 spp unless stated. **Render**
is the figure the renderer logs (`done in N ms`); **wall** is the whole
process. The gap was a fixed ~80 ms of start-up and decoding the 3.3 MB
background texture (since moved outside the timer and decoded once).

| Scene | Resolution | spp | Render | Wall |
|---|---|---|---|---|
| `assets/scenes/simple.lua` (5 spheres) | 256×256 | 1 | 16 ms | ~94 ms |
| `assets/scenes/macho-cows.lua` (17.4k triangles) | 256×256 | 1 | ~3490 ms | ~3580 ms |
| `assets/scenes/final_animation.lua`, one frame | 512×512 | 1 | — | ~230 ms |
| full 85-frame animation | 512×512 | 1 | — | ~20 s |

`macho-cows` over four runs: 3431, 3452, 3532, 3679 ms — 3490 ms, taken at
commit `3b5d72e` while `bvh not built (linear scan)` was still the only path.
`simple` over three: 20, 16, 16 ms.

**Two corrections came out of taking it:**

- **The scene is ~17.4k triangles, not ~35k.** Three cow instances share one
  5,804-face mesh (17,412), plus a 116-face buckyball, a 2-face floor, and six
  instanced arches of two `nh_box`es each, which `NonhierBox` expands to 12
  triangles apiece. `cow.obj`'s face lines are already triangles, so there is
  no quad split to double them. The old figure was roughly twice the truth.
- **The cow scene is ~218× slower than the sphere scene, not 33×.** The old
  ratio divided two *wall* clocks, and wall clock on `simple.lua` is 83%
  start-up — 94 ms of which only 16 ms is rendering. Comparing the render
  figures gives 3490 / 16. The fixed cost was diluting the very gap the number
  was meant to describe, and it flattered the linear scan by 6.6×.

**The gap it exposed, now closed:** the exit criterion asks for rays/sec, and
at the time nothing counted rays or linear-scan triangle tests — `bvh frame
totals` reported `0, 0`. Since 22 September `LinearScan` feeds the triangle
counter, and since 5 October the tree feeds both counters and rays are counted
by kind, all behind `RT_STATS=1`.

---

## 7. Off-staircase backlog

Cheap and worth folding in when you are next in the relevant file.

**Open:**

- [ ] **Experiment: mipmaps and ray differentials.** *After the deadline;
      wanted for its own sake, not required.* Step 9 stops at bilinear, which
      fixes magnified textures. Minified ones (a far checkerboard) alias, and
      the path tracer currently hides that by averaging jittered samples. The
      experiment: give each ray **differentials** (how it spreads to its
      neighbouring pixels, pbrt ch. 10) so a hit knows its **footprint** on the
      texture, build a **mipmap** chain per image, and filter trilinearly
      between two levels (anisotropic is the next rung). Measure it, don't
      assume it: render a distant textured floor at fixed spp with and without
      the mipmaps, and compare moiré and noise. GPU samplers do this in
      hardware, so it is also the theory behind the Vulkan phase's texture
      reads.
- [ ] **Read: Brownian motion and fractals.** *Extra; reading, not a step.*
      Added 27 October, after Perlin turbulence: a sum of octaves at doubling
      frequency and halving weight is fractional Brownian motion (fBm), a
      fractal noise. Worth reading the background behind the 7-octave sum.
- [ ] **Box grazes the tree misses.** *Found 9 October, present since the
      tree.* On `rtiow_final`, `BVH_VERIFY` finds ~20 mesh queries a frame
      where the linear scan hits a box (a 12-face mesh) and the tree does
      not: some at t ≈ 1.5e-5, a bounce ray re-hitting the face it left, the
      rest grazes at t ≈ 0.07–2. A box's faces are axis-aligned, so each
      leaf's bounds are flat on one axis, and a point the triangle test
      accepts can round to just outside a zero-thickness slab. First check:
      log one ray, its leaf box and the slab interval. Fix candidates: pad
      flat boxes by a few ulps, or a robust slab test (pbrt's
      `gamma(3)` widening). Gate: `BVH_VERIFY` silent on `rtiow_final`, and
      `bench_bvh.sh -m "linear iterative"` passing its image check there.
- [ ] **Image I/O through OpenImageIO.** *After the deadline.* Step 9 loads
      textures with lodepng: already vendored, PNG only, 8-bit sRGB decoded
      once at load with `DecodeSrgb` — more correct than the book's
      stb_image float path, which linearises with a plain 2.2 power. OIIO is
      what Cycles and Blender use: every format that matters (EXR, TIFF,
      PNG, JPG, HDR) plus a texture system with tiling, caching, mipmaps and
      filtering. That last part is the production version of the mipmaps
      experiment above, so do the two together. It is a heavy dependency
      against today's vendor-everything build, which is the cost to weigh.
- [ ] **Name what each `glm::vec3` is.** *After the deadline, beside option
      B.* Today every point, direction, normal and colour is a `glm::vec3`,
      so `position + colour` compiles. Two rungs:
      - **Aliases, about ten minutes.** `using Color = glm::vec3;` in a
        `core/color.h`, as RTNW's `using color = vec3;`, starting at
        `Texture::Value`. An alias documents intent and enforces nothing —
        it is the same type under a second name — but retargeting colour
        later (to a spectrum, as Cycles' `Spectrum` allows) becomes one line.
        While there, `MeshMap` in `scene_lua.cc` becomes `using` rather than
        `typedef`.
      - **Strong types, a real refactor.** Distinct `Point3`, `Vector3` and
        `Normal3` classes, as pbrt has: `Point - Point` is a `Vector`,
        `Point + Point` does not compile, and a `Normal3` transforms by the
        inverse transpose itself instead of `SceneNode::ToWorld` doing it by
        hand. That removes the bug class "transformed a normal like a point".
        The gate is the usual one: byte-identical renders, since nothing is
        computed differently. Interview line: *an alias documents intent; a
        strong type enforces it.*
- [x] **Light falloff** — `Light::falloff` was parsed and never read. Done
      30 November as step 7's G0: each shadow ray's contribution is divided
      by `c0 + c1*d + c2*d^2`. The default (1, 0, 0) divides by exactly 1, so
      all 18 baseline renders stayed byte-identical; `light_test` checks
      inverse-square, the default and (1, 1, 1).
- [ ] **Stratify the pixel jitter and the aperture disk.** Both are drawn
      independently at random, so `samples x lens_samples` is only a product
      and `lens_samples` means nothing on its own (step 5). Stratifying both
      2-D domains would cut variance at the same ray budget and give the two
      numbers separate meanings. The `TODO` sits at the jitter in
      `src/render/renderer.cc`; the out-of-focus noise in
      `renders/thin_lens/thin_lens_far.png` is what it would fix.
- [ ] **`Ray` getters are not `const`** — making them so (and the whole
      `IsHit` chain) removes the `const_cast` in `Sphere::IsHit`.
- [ ] **`Primitive::IsHit` returns `false`** instead of being pure virtual, so
      a primitive that forgets to override it silently renders nothing.
- [ ] **`NonhierBox` builds a 12-triangle mesh** per box. A box *is* an AABB —
      with step 8's slab test, boxes could get an analytic intersection free.
- [ ] **Pinholes along fan diagonals.** `kEps` (`1e-5`, `src/geometry/mesh.cc`)
      rejects hits with `beta < kEps` or `gamma < kEps`, trimming the two
      edges at corner a but not the third. A polygon is fanned from its first
      vertex, so each internal diagonal is an edge at a in *both* its
      triangles, and a ray within `kEps` of it misses both and passes through
      the mesh. Rare enough to hide in the sample average, but not watertight.
      Fix: test all three edges against `-kEps` so neighbours overlap; the
      nearest-hit rule makes the double hit harmless. Not byte-identical —
      gate on `BVH_VERIFY` and a before/after diff along the diagonals.
      *Merging `kEps` into `kEpsilon` was the old framing, and is wrong:*
      one is a fraction of a triangle, the other a distance.
- [ ] **Name `kEpsilon`'s three jobs apart.** The one `1e-6` in
      `src/render/sampling.h` is the ray's `t_min`, the scale of the nudge off
      a surface (`OffsetFromSurface`), and the floor on the squared length in
      the unit-ball rejection sampler. One constant per job, named for it, so
      changing one cannot move the others.
- [ ] **`Image` stores 3 `double`s per pixel** (24 bytes; 25 MB at 1024²).
- [ ] **`JointNode`** is A3 vestigial — bound as `gr.joint`, no `IsHit`
      override, unused by any scene.
- [ ] **`RENDER_BOUNDING_VOLUMES`** is a compile-time define branched on at
      runtime in the hot path.

**Done:**

- [x] **`RenderBand`'s sample count was named three things** — `chunk`,
      `passes`, `pass_offset`, against `total_samples` and
      `g_samples_per_pixel`. Now `samples_to_add` / `samples_done`, and
      `start_row` / `end_row` for the rows (checked 6 October).
- [x] **Background filename** was hardcoded to `"kh_stain_glass.png"` in the
      renderer. Now a scene parameter, `gr.set_background` (step 3); only
      scene files name it (checked 6 October).

- [x] **Thread count** from `std::thread::hardware_concurrency()`, and since
      6 October overridable with `RT_THREADS`.
- [x] **`RayTracer` is a `Ray`** — renamed.
- [x] **`using namespace std/glm` in three headers** — removed, from the five
      `.cc` files that had one too. Names are qualified (`glm::vec3`,
      `std::vector`), as the Google style pass required. It also removed a live
      hazard: our `Reflect` and `glm::reflect` take the same argument types but
      use opposite sign conventions, and until the directive went, overload
      resolution decided which one a call got.
- [x] **`premake4.lua`** removed — the old build system.
- [x] **Scene clutter** — `sample.lua`, `nonhier.lua`, `simple-cows.lua` and
      `mucho-macho-cows.lua` deleted: A3 leftovers, unreferenced.
      `glass_spheres_camera_near/_far.lua` differed only in fov, and are now
      one `glass_spheres_camera.lua` that renders both framings — verified
      byte-identical to the two it replaced. 19 scenes to 14.
- [x] **The renderer translation unit** — renamed to `src/render/renderer.*`,
      and its public entry points (`Render`, `SetLens`, `SetSamplesPerPixel`,
      `SetSnapshotInterval`, `SetOutputPath`) lost their coursework prefix.

**Open question:** step 7 introduces glTF, which overlaps with what the Lua
scene layer does today. Decide then whether Lua stays as the scene/animation
driver with glTF only for geometry, or whether glTF takes over. The animation
pipeline currently depends on Lua. *Leaning, 24 September:* both, split by
job. Lua keeps the tests and the animation, because both need exact, versioned
scenes; glTF from Blender becomes the route for exploration scenes.
*Settled 24 November, when step 7 was planned:* both. A `.glb` enters a Lua
scene through `gr.gltf`, and Lua stays the driver.

**Deliberately kept:** `polyroots.cc` is 1079 lines of which only
`QuadraticRoots` is called, but its cubic and quartic solvers are most of the
work for torus and cone primitives.

---

## 8. Repo notes

- **Extracted from the CS488 coursework repo.** It lived in a subdirectory of
  `IbukunSanni/computer-graphics-portfolio`; `git subtree split` preserved all
  31 commits of its history.
- **Standalone build.** The renderer is CPU-only and never needed OpenGL — the
  old build linked it against the course framework (and so GLFW, ImGui and
  OpenGL) for a single 19-line header, `math_utils.h`. That header now lives
  here and the GL stack is gone entirely.
- **Vendored** under `third_party/`: glm, lodepng, Lua 5.3.1.
- **Sources are grouped under `src/`** by concern (core, math, geometry, scene,
  render, lua), with includes written relative to `src/`. Moved with `git mv`,
  so `git log --follow` still works.
- **Warning-free** under GCC (`-Wall`) and MSVC (`/W3`). Their renders agree to
  within 0.154% of pixels on `simple.lua`, not exactly — a byte-identical
  comparison is only valid within one toolchain.
- No top-level licence chosen yet — see the README's provenance note.

### History moved out of code comments (2 November)

Code comments now point at nothing that can move without them: no history,
dates, plan steps, other functions or other files (the rule is in
`REFERENCE.md`, *Comments*). What those comments recorded is kept here.

**Why the code is the way it is:**

- **Progressive framebuffer** (`render/framebuffer.h`). The renderer once
  looped N samples per pixel and wrote the image once, so seeing 4 spp and
  64 spp meant rendering twice.
- **`Sphere::IsHit`** heap-allocated, and leaked, a `NonhierSphere` on every
  intersection test. Now one static unit sphere.
- **`ToLocal` / `ToWorld`** (`scene/scene_node.h`). `GeometryNode`
  transformed the ray, then delegated to `SceneNode::IsHit`, which
  transformed it again with the same matrix, so anything parented to a
  `GeometryNode` was displaced. Both node types now share these helpers.
- **`gr.render` takes a table.** It took ten positional arguments, every
  call site a row of unlabelled numbers. The positional form was removed,
  not deprecated, because it could not carry an optional field.
- **Course scaffolding** in `geometry/aabb.h` and `bvh.h` ("provided", "the
  intersection test itself is yours", "needed later if you upgrade to SAH")
  is gone. The SAH split exists and uses `HalfSurfaceArea`.
- **Our own `Rng` distributions** (`render/sampling.h`). libstdc++ and MSVC's
  STL draw different sequences from one seeded `mt19937`: 8.1% of pixels on
  `simple.lua` at 256² differed, some by a full channel.
- **The dielectric test** asserts over whichever draws transmitted. Before
  the Fresnel split, a single sample below the critical angle was
  guaranteed to.
- **`bench_ab.sh` pairs its runs** because the before binary measured
  29.3 s on 29 October and 35.5 s, then 41.0 s, on 1 November.
- **Next Week 10's choices**, also in its rung table: `kMinTreeChildren` is
  16 because `cornell_smoke` (6 to 8 children per node) ran 0.88× with a
  tree on every node; `HitChildren`'s small-node scan is kept apart from the
  tree walk because sharing one lambda cost ~6% (rungs 3b and 4b); `Box`
  divides rather than multiplying by 1/d, matching `Quad`, which is why the
  smoke box stayed byte-identical; `is_identity_` is set in the
  constructors and `SetTransform`, the only writers of `trans` as of
  2 November.

**Where scenes and tests came from:**

- `glass_spheres_camera.lua` replaced two near-identical scene files.
- `nonhier2.lua` is the deleted `nonhier.lua` with a transform on the root.
- `cornell_smoke.lua`'s room is `cornell_blocks.lua`'s, which is
  `cornell_quads.lua`'s.
- `mesh_uv.lua` and `mesh_uv_islands.lua` place the SMG as `smg_gun.lua`
  does; `smg_gun.lua` wears its full 4096² texture set.
- `thin_lens.lua` lights itself as `glass_spheres_camera.lua` does: one
  light at zero intensity, since `gr.render` wants a non-empty list.
- `uv_checker_cube.lua` is a separate file so `uv_checker.lua`, a
  `baseline.sh` render, keeps its hash.
- `bouncing_spheres.lua` is the book's layout; `rtiow_final.lua`'s
  `RTIOW_BOUNCE=1` is the same idea on this project's variant (boxes, a
  ship). `rtiow_final.lua`'s default render was step 8's benchmark.
- `byakugan.lua` is `tests/scenes/furnace.lua` at radiance 1.
- `macho-cows.lua` descends from the course's `simple_cows.py`.
- `tests/bvh_test.cc` checks the BVH against the linear scan it replaced;
  `tests/bsdf_test.cc` leaves energy to the furnace in `render_test.cc`, and
  `scene_lua.cc`'s kd + ks ≤ 1 warning is the precondition its energy
  checks run under.
- The `bench` record from `render/frame_stats` is read by `bench_bvh.sh` and
  `bench_ab.sh`.
