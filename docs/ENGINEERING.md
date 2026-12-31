# Engineering writeups

Notes captured while the work is fresh, for the engineering blog. Each entry is
a skeleton, not a draft -- enough to write the post later without re-deriving
anything.

---

## The next ten weeks: 4 January -- 12 March 2027

*Written 31 December 2026.* The renderer meets Blender, so v1 of the add-on
ships first. Then the GPU, as one project: this renderer's BVH traversal,
ported. **The target:** rendering tools for artists.

| Dates | Build | Done when |
|---|---|---|
| **4--8 Jan** | **Ship add-on v1.** Merge it, tag `blender-addon-v1`, record a 60-second demo, put it first on the site | The demo is live, and a stranger gets it in a minute |
| **11--15 Jan** | The article, ["From Lua and OBJ to Blender"](#from-lua-and-obj-to-blender-making-a-real-dcc-the-scene-editor). Beside it, one day at most splitting the add-on into modules | Published. After the split, `check_blender_addon.py` still passes in every mode |
| **18--22 Jan** | **GPU 1.** WebGPU compute: one ray per pixel against a few triangles | The hits match the CPU's |
| **25--29 Jan** | **GPU 2.** Vulkan compute set up, then the same small test | The same image, with no validation errors |
| **1--5 Feb** | **GPU 3.** The BVH uploaded and traversed in Vulkan | The hits match the CPU's on `macho-cows` |
| **8--12 Feb** | **GPU 4.** Profile it, fix the largest cost, write it up | Before and after numbers published |
| **15 Feb--12 Mar** | **The viewport.** Load a glTF, move a light, edit a material. Bounces, metal, glass and lights are ported as it needs them, each checked against the CPU | An artist can use it |
| **Every week** | 10 applications, two messages to people who do the job, 3 hours of interview practice, and drawing | Counted at the Friday check-in |

**Rules.**

- One build at a time. The order is fixed. Dates can move, and only on a
  Friday.
- If v1 ships early, the GPU starts early.
- If a GPU week slips, simplify the scene. The CPU comparison is never cut.
- Go deep on whatever blocks the current step. Everything else goes on the
  Friday list.
- The user writes the core of each piece. Claude explains, reviews and helps
  debug.

**After 12 March, one at a time:** hardware ray tracing against this
traversal, ReSTIR in the viewport, XPBD, a CUDA port of the traversal (sooner
if a job asks for it), and the Cycles patch.

**Add-on v2, not scheduled:** viewport rendering inside Blender, more of the
Principled BSDF, normal, roughness and emission textures, and reading each glTF
file once instead of three times.

**Paused until the viewport ships:** Sketch Relay, Iron Canvas, the
Kadriser-style viewer, the desert terrain, tiles, the denoiser and "Making it
move".

---

## The next two months: 22 October -- 20 December 2026

*The build is finished; the article moved to 11 January. Kept as the record.*

### Revised 24 November: glTF and the Blender add-on, 25 November -- 20 December

The user chose this on 24 November, ten days before the 4 December check-in
that was meant to choose it. Part 4 was published that day, and the site had
been live since 10 November, so nothing was locked from 25 November. This
plan fills that gap and replaces the 7--20 December row of the 9 November
plan below. The Kadriser slice moves to after 20 December. The lock's rule
stays the same: check-ins on Fridays 27 November and 4, 11 and 18 December; a
piece that slips moves the later ones; new ideas go on the 4 December list.

**The goal by 20 December:** a scene built in Blender renders here when this
renderer is picked from Blender's own Render Engine dropdown, close enough
to Cycles to show the two side by side. There are two tracks. glTF comes
first because the add-on hands the renderer a glTF file. Each piece runs on
its own. The technical detail is in ROADMAP, under [step
7](ROADMAP.md#step-7--triangle-meshes--gltf) and [the
add-on](ROADMAP.md#blender-render-engine-add-on).

| Dates | Piece | Done when |
|---|---|---|
| **Wed 25 Nov** | **G0.** Point lights get dimmer with distance, using the `falloff` triple that Lua already parses but nothing applies | A test shows that doubling the distance quarters the light. Every existing scene stays byte-identical (`baseline.sh --check`), because their falloff stays (1, 0, 0) |
| **26--27 Nov** | **G1.** Vendor cgltf. `gr.gltf` loads the meshes in a `.glb` into the scene graph, with transforms flattened | A cube exported from Blender as `.glb` and as OBJ renders the same in one Lua scene |
| **30 Nov--1 Dec** | **G2.** The camera comes from the `.glb` | One cube and one camera, rendered here and in Cycles from the same `.blend` at the same resolution: a difference image shows the silhouettes within a pixel |
| **2--4 Dec** | **G3.** Vertex normals, base colour and the [stated material mapping](ROADMAP.md#plan-25-november----20-december), tried on one real model | A Blender scene with a real model renders smooth-shaded. Its frame time is recorded, and its mean colour is measured against Cycles the way step 9's was. **Step 7 is done** |
| **7--8 Dec** | **G4.** Blender's lights: point lights from `KHR_lights_punctual`, and emissive materials | One point light in Blender gives a mean brightness here within 3% of Cycles |
| **9 Dec** | **B0.** Float output: the renderer can write linear `.pfm` | A PFM, sRGB-encoded, matches the same render's PNG within 1/255 |
| **10 Dec** | **B1.** The add-on's plumbing: a `RenderEngine` that fills the image with one colour | The engine appears in the Render Engine dropdown, and F12 shows the colour |
| **11--15 Dec** | **B2.** The handoff. On F12 the add-on exports the scene to `.glb`, runs `build/raytracer` on it, and reads back the PFM | F12 on the G3 scene shows this renderer's image inside Blender, the same image the command line gives |
| **16--17 Dec** | **B3.** Blender's settings: resolution, samples, progress and cancel | Ctrl+F12 renders a short turntable through Blender's frame loop, and Esc stops a render |
| **18 Dec** | Draft the article ["From Lua and OBJ to Blender"](#from-lua-and-obj-to-blender-making-a-real-dcc-the-scene-editor) from the captures | Drafted. It's published when it's ready, not by 20 December |
| **Every week** | 10 applications, two each weekday | Counted at the Friday check-in |

**Who writes what.** The user writes the core of each piece:

- the falloff;
- the loader's walk over nodes and primitives;
- the camera conversion;
- the material mapping;
- the add-on's `render()`.

Claude explains each piece's trap before it starts, then reviews. Claude may
write the plumbing: vendoring cgltf, CMake, and the comparison scripts.

**If it slips, cut in this order.** B3 goes first. Then G4's emissive
materials go, but point lights stay. Then G3's textures go, but the base
colour factor stays. The camera match is never cut, because it's the
article's hook.

**Capture as you go**, for the article (the list is under
[Planned](#from-lua-and-obj-to-blender-making-a-real-dcc-the-scene-editor)):

- the "before" (a Lua + OBJ scene), on 25 November, before G1 begins;
- the first wrong render in G2;
- the camera match's difference image;
- the add-on's first F12.

**What this drops.** Kadriser waits until after 20 December. Some pieces are
out of this window, and ROADMAP lists each one as after 20 December:

- triangle emitters (aiming at an emissive mesh);
- tangents and normal maps;
- the Principled BSDF beyond glTF's own material model;
- spot and sun lights (done 9 December, with area lights);
- viewport rendering.

### Revised 9 November: locked through 20 December

This replaces the plans below, which stay as the record. From 25 November,
the plan above replaces it.

| Dates | Build | Done when |
|---|---|---|
| **9--15 Nov** | Finish *The Rest of Your Life*: the [mixture density](ROADMAP.md#step-11--multiple-importance-sampling), written by hand | The book's Cornell box converges faster than with BSDF sampling alone, to the same result, measured; a furnace with a lamp in it stays flat. **Met 9 November:** 8.0× at equal time, the same image within noise |
| **16--22 Nov** | [Part 4, the speed article](#the-parts) | Published |
| **23 Nov--6 Dec** | The [site](ROADMAP.md#portfolio-site), from piece 2b step 3 | v1 live, with picking |
| **7--20 Dec** | Chosen at the 4 December check-in: glTF and the Blender sequence, or a first Kadriser-style slice | Set when it's chosen |
| **Every week** | 2--3 applications, starting with Maxon this week | The sent list grows every week |

**Why by hand.** NEE and MIS come up in rendering interviews, Maxon's
especially, and the interview is a blank file. Both densities already exist, so
the mixture is small: a coin flip between the two samplers, with
`pdf = 0.5 * light + 0.5 * material`.

**Two corrections to the exit.** Sampling only the lights doesn't meet it: on
the Cornell blocks at 100 spp the floor's standard deviation falls from 45.8 to
5.7, but its mean falls from 44.9 to 20.4, because that estimator is biased. The
comparison has to converge to the same result. And the plain furnace can't fail
for this work: it has no quad light, so the mixture never runs in it. The test
needs a lamp at the environment's radiance: a closed box of faces turned
outward, because a lamp emits from one side and two faces back to back leave a
dark rim between them. Every direction still sees the same
radiance, so an albedo-1 sphere must still vanish.

**What this drops.** The desert terrain and the WebGPU path tracer move to after
20 December, and glTF and the animated sequence stay there unless chosen on
4 December. Henyey-Greenstein and the experiments wait until the exit is met.
**The cost:** visualization roles like Landmark's get no new evidence until the
site resumes on 23 November.

**The rule that comes with the lock.** Friday check-ins still cover what
shipped, what slipped and what moves, and a slipped week moves the later ones.
New ideas, postings and advice go on a list read on 4 December. The only earlier
exception is a posting that closes first.

**Before 4 December:** answer the questions under [a tool for
creatives](ROADMAP.md#a-tool-for-creatives-idea-2-november) for Kadriser: what
one thing a user would come back for, what this renderer adds that a generic
tool can't, and how it sizes against 20 December.

### Revised 1 November: simplified, WebGPU first

**Who I am, in one line.** A software developer with 4+ years of production
work (Valsoft, BFN, Qucoon) and a Waterloo Master's in ECE (AI/ML), who
built a C++ path tracer checked against Blender's Cycles and now builds
WebGPU visualization for large data.

**The target.** Graphics and visualization developer roles, Waterloo region
first: Maxon (Redshift) and Christie next, Landmark and Mappedin already
sent. The work below is chosen to answer what those postings ask for:
WebGPU, large data at interactive rates, level of detail, streaming,
picking, GPU programming, profiling.

**The focus: WebGPU, starting now.** The raytracer has done its job as
evidence (a path tracer, a measured BVH, a Cycles match, five posts). It
comes back in weeks 7--8 as the reference for a GPU path tracer.

| Week | Build | Alongside | Done when |
|---|---|---|---|
| **3** (2--8 Nov) | [Site](ROADMAP.md#portfolio-site) pieces 1--3: triangle live on Pages, the dragon at 60 fps, picking | Mon: apply to Maxon Redshift and Christie | A live URL; 871k triangles at 60 fps with frame time on screen; a click marks the picked point |
| **4** (9--15 Nov) | Site pieces 2b, 4, 5: the stage, the no-WebGPU fallback, the pages | A post: the WebGPU dragon | **Site v1 live**, linked from the README and dev.to |
| **5--6** (16--29 Nov) | [The desert terrain](ROADMAP.md#v2-first-the-desert-terrain): real elevation data, LOD, streaming, culling, picking | A post: the desert | Its [definition of done](ROADMAP.md#v2-first-the-desert-terrain): 60 fps across the whole field, never fully loaded, numbers on the page |
| **7--8** (30 Nov--20 Dec) | **A path tracer in WebGPU compute**: the raytracer's spheres, quads, BVH traversal and diffuse, metal and glass materials, on the GPU. Its CPU reference, Next Week 10's top-level BVH, is done (3 November) | A post: the same scene on CPU and GPU | The GPU image matches the CPU's within noise; speed-up measured; running live on the site |
| **Every week** | -- | 2--3 applications | The sent list grows every week |

**Parked until after 20 December**, each with its plan intact in
`ROADMAP.md`: Making it fast (tiles,
NEE, the denoiser), *The Rest of Your Life* (MIS), glTF, the Cycles patch,
and Vulkan. **The cost, stated:** NEE and MIS come up in rendering
interviews (Maxon's especially), and a merged Cycles patch was the strongest
single signal for creative-tools companies. If Maxon replies, NEE moves
first.

*Revised 3 November:* Next Week 10 ran ahead of the site from 1 to
3 November and is done (both targets met; the book's frame in 154 s), so
week 3's site work starts 3 November, two days late. **The build focus is
the site and its GPU work**, the visualization the target roles ask for.
The raytracing track's next step is **part 4, the speed article**: its
outline, sources and figure checklist are under [the parts](#the-parts)
below. It isn't written yet, and like every post it runs alongside the
build; which week it lands in is decided at Friday's check-in (6 November).
The rest of Making it fast stays parked, as above.

*Revised 4 November, locked until Friday's check-in (6 November):* **the
focus is *Ray Tracing: The Rest of Your Life***, the third book, ahead of
the site. Why: rendering roles first. NEE and MIS come up in rendering
interviews, Maxon's especially; the book finishes the series; and about
half of it is already built here (the BSDF interface, pdfs, cosine
sampling, Russian roulette, NEE for point lights). The new parts are
stratified samples, sampling area lights directly (step 10) and mixture
densities (step 11). **Done when** the book's Cornell box converges faster
with light sampling than without, measured, and the furnace stays flat.
Section by section, in this codebase's style, as *The Next Week* was.
**The site is paused**, not dropped: the dragon and the glass panes are
live, and it resumes at piece 2b step 3. **The cost:** visualization roles
like Landmark's get no new evidence this week. **The rule that comes with
the lock:** new ideas, postings and advice go on a list read at Friday's
check-in, and the plan doesn't change between Fridays unless a posting
closes before then. It changed six times between 2 and 4 November.
Applications still go out alongside: Maxon and Christie are due.

### The plan as it stood on 31 October

**The setting.** Two months away from the day job, full time on this. The
target is unchanged: rendering and creative-tools companies of the kind that
exhibit at SIGGRAPH, plus roles like Landmark's geoscience visualization
along the way. The test for every item: does it move an offer closer by
Christmas?

**The goal by 20 December: both books finished and the pieces put
together.** *Ray Tracing: The Next Week* and *Ray Tracing: The Rest of Your
Life*, each section built in this codebase's style, with this project's
gates; then glTF, so Blender is the scene editor, and an animated,
motion-blurred sequence built there. *Revised 23 October* from the first
version of this plan, which deferred step 12 and step 7: they were already
the plan, and a Blender scene rendered here as an animation is the
creative-tools story. Vulkan moved to January instead; the site's WebGPU
viewer is the GPU work before then.

**Where each book's chapters land:**

| Book, chapter | Here | Week |
|---|---|---|
| *Next Week* 3, BVH; 4, textures | Steps 8, 9 | ✅ done |
| *Next Week* 2, motion blur | Step 12, moving spheres. ✅ *23 Oct*, moved up from week 8 | 1 |
| *Next Week* 5, Perlin noise | New texture | 1 |
| *Next Week* 6, quadrilaterals | New primitive. ✅ *28 Oct* | 1 |
| *Next Week* 7, lights | Emissive geometry, step 10's first half; the Cornell box from quads | 2 |
| *Next Week* 8, instances | Already the scene graph: render the book's scene to confirm | 2 |
| *Next Week* 9, volumes | A `ConstantMedium` primitive wrapping a boundary, and an `Isotropic` material, the book's name kept (an `Anisotropic` one is scaffolded beside it). Two changes the book doesn't need: `IsHit` has no `Rng`, so the ray carries one; and the integrator's cosine is skipped where `HasSurface()` is false | 2 |
| *Next Week* 10, the final scene | The book's showcase render. About 1,400 objects, so it brings the top-level BVH (`Bounds()` per primitive, `PadToMinimums` back) | 2 |
| *Rest of Your Life* (all) | NEE and MIS, steps 10 and 11. The BSDF interface, pdfs and cosine sampling already exist (step 3); the book's "sampling lights directly" and "mixture densities" are the new parts | 5--6 |

*Revised 28 October:* the rest of *The Next Week* moved up to week 2,
straight after quads, so the book is finished in one run while each chapter
still builds on the last (quads → light panel → Cornell box → final scene).
The site moves to weeks 3--4 and part 4 to week 5.

*Revised 29 October:* part 4 becomes **"Making it fast"**: the BVH story,
then every speed-up after it, measured on the same scenes, ending on an
animation keyed in Blender and exported as CSV, the way
`final_animation.lua` already reads its keyframes. NEE moves into it, tiles
(step 6) come back as its threading rung, and a denoiser is added. It takes
weeks 5--6, so MIS moves to week 7, glTF to week 8, and step 12's rest and
part 6 to after 20 December. The GPU stays in January.

**What earns a place**, and why:

- **NEE and MIS.** Every rendering interview reaches them; without them this
  is not a production path tracer. Read Cycles' versions alongside.
- **A merged Blender/Cycles patch.** The strongest single signal to these
  companies. Review takes weeks, so it starts in week 4 and runs in parallel.
- **The GPU: the site's WebGPU viewer** in weeks 3--4, then Vulkan compute
  BVH traversal in RenderDoc in January. The top-level BVH built in week 2
  is the CPU reference for it: TLAS over BLAS, the shape Vulkan uses.
- **glTF in week 7, not sooner.** A Blender scene is lit by area lights,
  which only converge once NEE exists (weeks 5--6), so glTF waits for it.
- **Visibility.** A post every two weeks, and applications every week.

| Week | Build focus | Alongside | Done when |
|---|---|---|---|
| **1** (22--28 Oct) | Fresh baseline ✅ *23 Oct* · *Next Week* 2, motion blur ✅ *23 Oct* · *Next Week* 5, Perlin noise ✅ *27 Oct* · 6, quads ✅ *28 Oct* | Landmark and Mappedin applications ✅ *27 Oct*; part 5 voice pass | Applied; part 5 ready; the book's Perlin and quad scenes render, baseline still identical |
| **2** (29 Oct--4 Nov) | *Next Week* 7, lights ✅ *28 Oct* · 8, instances ✅ *29 Oct* · 9, volumes ✅ *30 Oct* · 10, the final scene, with the top-level BVH | Publish part 5 ✅ *29 Oct* | Cornell box, smoke and final scene render; the top-level BVH's speed-up measured: final scene ≥20×, smoke box ≥1.5× ([definition of done](ROADMAP.md#definition-of-done-next-week-10)); baseline still identical; **The Next Week finished** |
| **3--4** (5--18 Nov) | [Portfolio site](ROADMAP.md#portfolio-site) v1, timeboxed to 2 weeks | Week 4: build Blender from source, pick a Cycles issue | Site live, dragon at 60 fps, picking works; Blender builds; issue chosen |
| **5** (19--25 Nov) | [Making it fast](ROADMAP.md#making-it-fast), rungs 1--5: before-numbers, tiles, stratified samples, NEE (step 10) | Draft the Cycles patch | Tiles bit-identical across thread counts; NEE on the Cornell box; patch drafted |
| **6** (26 Nov--2 Dec) | [Making it fast](ROADMAP.md#making-it-fast), rungs 6--7: the denoiser, the CSV animation rendered with all of it | Publish part 4, "Making it fast" · submit the Cycles patch | Every rung's before/after in `docs/data/`; the animation renders; part 4 published |
| **7** (3--9 Dec) | *Rest of Your Life*: MIS (step 11), the rest of the book | A post on MIS | The book's Cornell box converges faster with NEE and MIS than without, measured; the furnace still flat; **both books finished** |
| **8** (10--20 Dec) | Step 7: glTF via cgltf, Blender as the scene editor. First milestone, kept sacred: a cube and a camera matching Blender's framing; then meshes, vertex normals, area lights through NEE | -- | A Blender scene renders here at Blender's framing |
| **January** | Vulkan compute BVH traversal, debugged in RenderDoc | -- | GPU hits match the CPU's |
| **Every week** | -- | 2--3 applications | The sent list grows every week |

**After 20 December, still waiting:** step 12's rest (transforms
interpolated over the shutter, an animated sequence from a glTF scene) and
part 6, "Making it move"; the Blender render-engine add-on (it
needs step 7 first; decide glTF against OpenUSD for it), glTF materials beyond base colour, and simplex noise (an
afternoon: beside `Perlin`, 4 corners in 3D instead of 8; measure the speed
and compare on the cube scene, a short "Perlin against simplex, measured"
post).

**Rules.**

- **Every change that should alter nothing runs `scripts/baseline.sh
  --check`** (18 renders, ~5 seconds). A change that should alter pixels
  says which, and re-records the baseline in the same commit.
- **One build focus a week.** Writing and applications run beside it, never
  instead of it.
- **Every item keeps an exit criterion**, as the staircase does. When
  something is not finishing, cut scope, not quality.
- **Friday check-in:** what shipped, what slipped, what moves. A slipped
  week moves the later ones; it does not get doubled up.

---

## Deadline

**The renderer has to be working by 10 October 2026.** Working is defined, and
it is deliberately not the whole staircase. **Met on 9 October:** all four
required steps passed their exit criteria, a day early.

*(Moved twice. The original date was 30 September, and it slipped to
3 October and then to 10 October. On 5 October step 8's tree build was
committed and its traversal was in progress; step 9 had not started.)*

- ~~**Step 4** -- refraction and reflection~~ **done 13 Sep**: η² scaling, then
  caustics, measured at 1.98x floor brightness
- ~~**Step 5** -- thin-lens camera and defocus blur~~ **done 22 Sep**: rack
  focus measured at 0.99x pinhole sharpness in focus and 0.32x out; a mirrored
  camera basis and a half-pixel pixel-grid offset fixed on the way
- ~~**Step 8** -- BVH~~ **done 9 Oct**: 204x on `macho-cows` and 304x on
  `cornell_box` against the linear scan, one binary each; recursive and
  iterative within noise, and the profiler shows why -- the walk is ~34% of
  the frame either way, spent on the work at each node rather than on
  reaching it
- ~~**Step 9** -- textures~~ **done 9 Oct**: followed *Ray Tracing: The Next
  Week*, chapter 4 -- solid colour, spatial and UV checkers, sphere UVs,
  image textures through lodepng -- then OBJ `vt` and barycentric UVs; the
  exit, the textured SMG gun, matches Blender's Cycles to within 0.02/255 in
  mean colour

**Stretch goal: step 12, motion blur. Not attempted by the 10th.** Moved out
of the required list on 22 September, with eight days left and nothing
committed since the 13th.
Nothing else still planned depends on it, and it was last in the order anyway,
so it can slip without taking anything down with it. Attempt it only once 5, 8
and 9 have passed their exit criteria.

**Steps 6, 7, 10 and 11 -- multithreading, glTF, next event estimation, MIS --
are out of scope for the 10th.** The staircase's "do not start N+1 until N
passes" rule is being broken on purpose to skip them. The work continues after
the date; this is the line for calling the first pass done.

Three of the steps still planned have exit criteria written against work that is
now out of scope. Restate them before starting, or they will drag step 7 back in
through the back door:

- **Step 9** says *a textured glTF model matches a reference render*. There will
  be no glTF loader by the 10th. Score it against an OBJ model instead -- which
  still needs `vt` parsing and a UV in the hit record, neither of which exists.
- **Step 8** wants a before-number that step 7 was going to produce. Take it from
  the existing OBJ path: `macho-cows.lua` is 17.4k triangles and logs `bvh not
  built (linear scan)` today, so it is already the right scene to measure.
- **Step 12** is written as instancing *and* motion blur over a shared BVH. The
  blur half -- time on the ray, transforms interpolated across the shutter -- is
  what the stretch goal needs. The shared-BVH instancing path can wait.

**Step 6 stays out, but know what that costs.** 16 threads once measured 2.05× on a
14-core, 20-thread machine, mostly from a background copy since fixed. Re-measured
3 November, 20 threads give 8–9×, but 2 threads give only 1.52×: the static bands
are unevenly loaded, which is what tiles fix. Both the step 8 profiling writeup and the step 12 animation are
render-time-bound, so skipping tiles makes every remaining measurement slower to
take.

---

## Publishing plan

**Ship this as a series, not one post.** A single write-up at the end means one
publication, written when the details have gone cold, about work whose
intermediate states no longer exist. Posts published as the work lands
means the deadline produces a series instead of an artefact -- and each post is
written the week its bugs are still fresh.

The parts below already match the natural boundaries of the remaining work, so
this costs no extra effort. It only requires deciding *before* each part that
the images and the commit range belong to it.

### The mechanic

Two habits make a part self-contained. Both have to happen while the work is
live; neither can be reconstructed afterwards.

**Tag the boundary.** When a part is done, `git tag post-N-<slug>`. The commit
range for that post is then `post-(N-1)..post-N`, which gives you the diff and
the order things actually happened in.

It does **not** give you the narrative. Commit messages here are capped at
three lines on purpose, so `git log` scopes a post but cannot draft one. The
prose has to be written when the work lands, into the docs: `ROADMAP.md` for
what changed and why it was next, this file for derivations, measurements and
bug stories. A part with no entry here by the time it is tagged is a part that
will be reconstructed from memory later, badly.

**Put the images in `docs/images/`.** This is not optional bookkeeping:
`renders/**/*.png` is in `.gitignore`, so anything left in `renders/` is not
tracked and will not survive. A render intended for a post has to be copied to
`docs/images/` deliberately, into its topic's folder (`docs/images/README.md`
lists them).

**Capture the wrong image too, at the moment it is wrong.** The most valuable
picture in any of these posts is the broken one -- the black sphere, the
missing TIR, the fireflies. Once fixed it is gone forever, and no amount of
writing reconstructs it. Screenshot the failure before fixing it, every time.
This is the single habit most likely to be skipped and most regretted.

### Slides

**Any talk built from a post is Quarto + Reveal.js:** a `.qmd` beside the
post in `posts/`, with `format: revealjs`, built by `quarto render`. It is
plain text, so it diffs and lives in git with the code; LaTeX and code blocks
work as they do in the posts; and the output is HTML that can be hosted or
sent as-is. The same rule as the posts applies to its content: figures come
from `docs/images/` and numbers from `docs/data/`, never re-typed, so a deck
cannot quote a figure the repository no longer supports.

### The parts

| # | Post | Work tagged | Publish by | Hero image |
|---|---|---|---|---|
| 1 | The white furnace test ("Apparently, Bland 2D Grey Squares Are Important to My 3D Renderer") | `post-1-energy-conservation` | **published 21 Oct**, [dev.to](https://dev.to/ibukunsanni/apparently-bland-2d-grey-squares-are-important-to-my-3d-renderer-21fo) | the flat grey furnace render |
| 2 | Refraction in five rungs | `post-2-refraction` | not set | one render per rung |
| 3 | Depth of field, and a measured rack focus | `post-3-depth-of-field` | not set | `step5-rack-focus-near.png` / `-far.png` |
| 4 | Making it fast ("Making it fast: time for some optimization") | `part-4-making-it-fast` | **published 24 Nov**, [dev.to](https://dev.to/ibukunsanni/making-it-fast-time-for-some-optimization-2n42); every step re-measured 13 Nov on the two Cornell boxes (below) | the two Cornell boxes, the blocks and the three vehicles, at 20,000 spp |
| 5 | Textures, checked against Blender ("My Renderer and Blender Painted the Same Gun") | `post-5-textures` | **published 29 Oct**, [dev.to](https://dev.to/ibukunsanni/my-renderer-and-blender-painted-the-same-gun-32af) | `step9-06-smg-gun-vs-blender.png` |
| 6 | Making it move | after step 12 | not set | the ugly 16 spp draft |
| 7 | The final render, and everything that broke | last | not set | the finished shot |

Planned on 7 September as five parts. The tags have since moved the plan:
part 3 went to depth of field when step 5 closed, step 9 earned a part of
its own, and "Making it move" waits on step 12's motion blur. Step 8's
close-out data landed after step 9 had begun, so it sits in
`post-4-bvh..post-5-textures`, in the commit that adds the profiles.

**Part 1 -- Energy conservation, and how to prove it.** *Published 21 October
as the white furnace test, from `posts/energy-conservation.qmd`. It kept to
the furnace; the sampler material below moved to `posts/sampler-checks.qmd`,
an unpublished draft.* The plan as written: The BSDF interface, the furnace test at two levels, and the
two things worth a reader's time: why the obvious `f*cos/p` sampler check is
*degenerate* for a Lambertian -- it returns the albedo even when `Sample()`
draws garbage, because the pi and the cosine cancel algebraically -- and
Malley's method, where `E[cos] = 2/3` on the hemisphere is literally the same
integral as `E[sqrt(1-r^2)]` on the disk. Deleting the half-vector Jacobian
fails 8 of 8 sampler checks, which is the proof the tests bite. The hero image
is a flat grey square, and the caption is the joke: this is what correct looks
like.

**Part 2 -- Refraction in five rungs.** The rungs in ROADMAP step 4 each
require a render to verify, so the image sequence is free: mirror sphere,
Fresnel rim brightening at grazing, transmission, TIR. The ideas are a
dielectric reflecting *and* refracting rather than one or the other; delta
pdfs and why `Eval()`/`Pdf()` correctly return 0 for a mirror (the same
zero-measure argument that stops BSDF sampling ever hitting a point light,
pointing the other way); and the eta^2 radiance scaling across an interface,
whose exponent is set by what the renderer transports rather than by the
physics statement -- and which the furnace cannot score at all, in a way that
is a better story than catching it would have been.

**Part 3 -- Depth of field, and a measured rack focus.** The thin lens as
ROADMAP step 5 built it, scored rather than eyeballed: in focus at 0.99x the
pinhole's sharpness, out of focus at 0.32x. Two bugs that no single render
showed -- a mirrored camera basis and a half-pixel offset in the pixel grid --
and the bokeh shapes the aperture cut-outs make.

**Part 4 -- Making it fast.** *Narrowed 3 November to what is measured:
the BVH, the scene tree and threads.* (It was widened on 29 October to
every rung of [Making it fast](ROADMAP.md#making-it-fast), ending on the
animation. Those rungs -- tiles, stratified samples, NEE, the denoiser --
wait until after 20 December and get a part of their own once built.)
"Fast" here means rays per second for the same image; time to a given
noise level belongs to that later part.

*Narrowed 13 November to the two Cornell boxes*, the blocks and the three
vehicles: every step below is re-run on their 300² `_small` scenes (from
`nw10-speed.csv` line 303 on), and the post quotes no other scene. The
outline's other numbers (`nw_final`, the smoke box, step 8's test scenes)
stay here as history; the post's tables replace them.

**The story in one line** (13 November): the Cornell box with three
vehicles went from 68.4 s a pass on one thread with no optimisations to
10.6 ms with all of them, more than 6,000×, and the box with two blocks
≈28×, with every image byte-identical along the way. (Until 13 November it
was the book's final frame, about 35 hours on one thread before, an
estimate, and 154 s after.)

**Outline**, one section per measured step, every table from a file
(numbers from the 13 November re-run, ROADMAP's [ladder on the two Cornell
boxes](ROADMAP.md#the-ladder-on-the-two-cornell-boxes-13-november)):

1. *The cost.* Why each scene is slow: the vehicles' triangles, 21,024
   tests per ray on the linear scan; the blocks' scene graph. Chapter 8's
   first warning: three times the quads cost 2.4× the time.
2. *Measuring on a laptop that throttles.* The same binary from 26 s to
   37 s inside one session; paired ABBA rounds and the geometric mean; the
   byte-identical gate that makes a speed-up only a speed-up; and the
   13 November finding, that a run of minutes loses clock, so the slow side
   runs at fewer samples and the two compare time per sample.
3. *The mesh BVH* (step 8), the BVH half below: linear to tree on the
   vehicles, 323× per sample, 21,024 → 1.07 triangle tests per ray;
   recursive against iterative, prediction first: iterative 9% faster on
   the vehicles with the median split, no difference with SAH; SAH 1.06×
   for a third fewer tests. Nothing on the blocks, which have no meshes.
4. *The scene graph's turn* (Next Week 10's ladder): bounds; culling,
   2.70× on the blocks and 1.74× on the vehicles; the identity skip; the
   top-level tree, which slowed the blocks (0.842×) until the 16-child
   threshold took it off them; the box primitive, which neither scene uses;
   the small-node scan.
5. *Threads.* 9.37× and 10.15× at 20 threads with no optimisations; 8.85×
   and 7.79× for the final build; about 2× at 2 threads, so the band
   imbalance doesn't show on these scenes.
6. *The result, split honestly.* ≈28× and more than 6,000× end to end:
   about 10× threads, then about 3× and about 700× the optimisations; the
   mesh BVH alone is 323× of the vehicles' 705×. What was not done (tiles,
   SIMD, SAH or nearer-first in the top-level tree, NEE for area lights),
   and what the book itself reports: two speed-up figures for its BVH and
   no render times.

The BVH half: step 8's ladder is the outline, and every rung that changes speed leaves rows in
`docs/data/step8-bvh.csv`, so the post's tables come from a file rather than
from memory. In order:

1. Instruments first, on the path about to be replaced.
2. The median split, and the checkpoint where `AABB::Hit()` still returns
   `true` and the triangle count must match the linear scan to the digit.
3. The slab test and tightening `t_best`.
4. Recursive against iterative traversal. This should be the most quotable
   section: two implementations that the counters prove do identical work, so
   the whole clock difference is the recursion itself. The prediction goes in
   the post ahead of the result.
5. Front-to-back ordering, then SAH.

The showcase is the rays/sec table (linear, recursive and iterative, from
one binary on one day); *re-measured 13 November* on the vehicles, 46.6 k
rays/s on the linear scan to 15.0 M with the tree, and 41.0 k to 29.4 M
with every optimisation, each pair from one session. *Narrowed 12 November:* the post's images are two
renders, the Cornell box with its two blocks and the Cornell box with three
vehicles; the tests-per-ray chart and the node-visit heatmap are dropped.
It needs before/after rays-per-second on the same scene and an explanation of
where the remaining time goes. This is the one a tools company reads most
closely.

**Sources, never re-typed:** `docs/data/nw10-speed.csv` lines 261–626,
the two Cornell boxes (through `scripts/nw10_summary.py`, which names every
session by line, and the three figure scripts, `speed_overlay_figure.py`,
`speed_times_figure.py` and `speed_threads_figure.py`); ROADMAP's [ladder on
the two Cornell boxes](ROADMAP.md#the-ladder-on-the-two-cornell-boxes-13-november);
and the two renders,
`docs/images/bvh/speed-cornell-blocks.png` and
`docs/images/bvh/speed-cornell-vehicles.png`.

**To make before writing:**

- [x] A summary script for `nw10-speed.csv`, as `bvh_summary.py` is for
      step 8: `scripts/nw10_summary.py`.
- [x] The ladder figure, made as one overlay graph instead of a bar per
      rung, on a log axis (`scripts/speed_overlay_figure.py`). *Narrowed,
      13 November,* to the two Cornell boxes, every step re-run on them.
- [x] The thread-scaling curve, 1 to 20 threads, against ideal
      (`scripts/speed_threads_figure.py`); the two Cornell boxes, 13
      November.
- [x] The measured times beside the ratios: time per pass at every step,
      each session's older and newer build, on a log axis
      (`scripts/speed_times_figure.py`), 13 November.
- [x] The two images, the Cornell box with its two blocks and the Cornell
      box with three vehicles, both at 20,000 spp. *They replace, 12
      November,* the hero (`before` on the book's frame for about 154 s
      beside the 1,000 spp frame), step 8's tests-per-ray chart and the
      node-visit heatmap.
- [ ] Optional: the book's reference code timed per thread on the same
      frame. Without it, the post claims nothing about being faster than
      the book.

**The claims, worded once here so the post can't drift** (13 November):
about 10× from threads (9.37× and 10.15×, no optimisations); from the
optimisations, about 3× on the blocks and about 700× on the vehicles (3.10×
and 705× per sample, SAH included); about 28× and more than 6,000× end to
end. Never a vehicles ratio from a run longer than the laptop holds its
turbo power, and never the mesh BVH beside the blocks, which have no meshes.
Images byte-identical at every step. The big images' ≈2.9 hours and
≈250 days without optimisations are estimates, and the post says so.
(Until 13 November: about 100× from the ladder, about 8× from threads,
≈670× on the final scene.)

**Part 5 -- Textures, checked against Blender.** *Ray Tracing: The Next Week*,
chapter 4, in this codebase: a checker cut from space beside one painted in
(u, v), and why the first makes patches on a sphere; image textures decoded
from sRGB on load; OBJ `vt` and the barycentric weights that place a hit both
on the triangle and on the texture. The exit is a measurement, not a look:
the textured SMG gun within 0.02/255 of Blender's Cycles in mean colour. The
wrong images are ready: the floor rings that double-precision spheres
removed, and the Blender script painting one of the ship's six parts.

**Part 6 -- Making it move.** The animation pipeline, the camera path, and the
discipline of rendering the whole sequence badly before making any frame good.
Shorter than the others. Fine.

**Part 7 -- The final render, and everything that broke.** The shot, a short
architecture note, and the bug collection: the shadow ray's `MAX_T` letting
geometry behind a light cast shadows, the 372x background copy, the chained
comparison `i < loopMAX < 4` that accidentally implemented textbook rejection
sampling. The `## Candidates` list below is the raw material -- entries move up
here as they are used.

*(The double-transform entry under `## Queued` is the odd one out in this
collection: it is the only bug here that never produced a wrong render, so it
argues for reading over debugging rather than the reverse. If part 7 gets
crowded, it is the one that can stand alone as its own short post.)*

---

## Queued

### Malley's method: the lens sampler turned out to be the hemisphere sampler

**The hook.** `SampleUnitDisk()` was written for depth of field -- step 5, the
thin-lens camera, where the disk is a physical aperture. It turned out to be
the whole of cosine-weighted hemisphere sampling for step 3's BSDF, where
nothing in the scene is disk-shaped at all.

**The claim.** Take a uniform sample on the unit disk and project it straight
up:

    (x, y) uniform on the unit disk
    z = sqrt(1 - x^2 - y^2)
    -> (x, y, z) is cosine-distributed on the hemisphere

**Why it holds.** Solid angle projects onto the disk as `dA = cos(theta) dw`.
A uniform disk has density `1/pi` per unit area. So

    p(w) = (1/pi) * cos(theta)

which is exactly the cosine pdf. No rejection step, no trig, one sqrt.

**Why it matters -- the cancellation.** Lambertian `fr = rho/pi`, cosine pdf
`cos/pi`, and the Monte Carlo estimator wants `fr * cos(theta) / pdf`:

    (rho/pi) * cos(theta)
    --------------------- = rho
        cos(theta)/pi

Everything cancels. Throughput multiplies by albedo per bounce and nothing
else. That is why the furnace test works: albedo 1 means throughput stays 1
forever, so the sphere returns exactly the environment radiance and vanishes
into it. The test is a direct probe of whether `fr`, `pdf` and the cosine
agree -- dark means a lost factor, bright means one counted twice.

**The trap worth writing about.** One primitive, two consumers, for unrelated
reasons: the lens because an aperture transmits uniformly over its area,
Malley because the projection happens to produce cosine weighting. Coincidence,
not shared physics. A shaped aperture -- hexagonal bokeh, a bladed iris -- is a
correct change for the lens and would silently break the BSDF, whose `Pdf()`
would stop matching what `Sample()` draws. **The furnace does not catch it.**
Measured by mutation on 22 Sep: with a hexagon in `SampleUnitDisk`, all 10
render tests pass, because the Lambertian weight is exactly rho for any drawn
direction and a uniform environment cannot tell where directions went. The
sampler moment tests catch it. Written up in `posts/malleys-method.md`.

**How it was resolved, 25 Sep.** The lens got its own primitive rather than a
veto on shaping it. `src/render/aperture.h` holds the cut-outs -- hexagon,
star, heart, crown -- each a mask inscribed in the unit circle and sampled
uniformly by rejection, and `ThinLensRay` draws from `SampleAperture` while
`SampleUnitDisk` keeps serving Malley alone. A scene picks one with
`aperture = 'star'` on `gr.render`. The disk case still routes to
`SampleUnitDisk`, so a scene that asks for nothing renders byte-identically;
that is the check that the split changed no picture.

**Verification.** 2M samples through the disk sampler:

    E[r]   = 0.66668   (uniform disk: 2/3)
    E[r^2] = 0.50000   (uniform disk: 1/2)
    E[x]   = -0.00006  E[y] = -0.00039
    quadrants: 499855 499219 499872 501054

---

### The transform that was applied twice, in a scene that could not show it

**What was observed.** Nothing. Every scene in the repo rendered correctly
and still does -- `hier`, `instance`, `nonhier`, `macho-cows` and `simple`
all came out byte-identical across the fix. No scene nested anything under a
`GeometryNode`, and that is the only configuration where the bug fires. It
was found by reading `GeometryNode::IsHit` during the Step 0 sweep, not by
looking at a wrong picture. That is the reason this one is worth writing up:
every other bug story here starts with a bad render.

**What the code assumed.** That `SceneNode::IsHit` was a reusable "intersect
my children" helper, so a `GeometryNode` could handle its own primitive and
then delegate the rest upward. The naming actively encourages it -- the
base-class method is the generic one, so calling it from the derived class
reads like reuse rather than like a second pass.

**Why that is wrong.** `SceneNode::IsHit` was never "intersect my children".
It was *transform into my space, intersect my children, transform back* --
three steps welded into one function, of which only the middle one was what
`GeometryNode` wanted. Delegating to it ran the transform a second time:

    GeometryNode::IsHit(ray)
      local  = T^-1 * ray            <- first application
      primitive->IsHit(local)        <- correct, sees T^-1
      SceneNode::IsHit(local)
        local2 = T^-1 * local        <- second application, same matrix
        children->IsHit(local2)      <- wrong, children see T^-2
        record = T * record          <- restored twice, symmetrically
      record = T * record

The restore is doubled too, so what comes back is self-consistent: no NaN, no
corrupt normal, no missing geometry. The child is simply somewhere else. For
the test scene's parent translate of `(150, 0, -400)`, a child authored at
`(0, 150, 0)` is intersected as though it sat at `(0,150,0) + 2T =
(300, 150, -800)` -- displaced by exactly one extra copy of the parent
transform, and pushed 400 further from an eye at `z = 800`, so smaller with
it. *(Derived from the matrices, not yet measured -- see the open item.)*

**The second bug, in the same function.** The child loop ended with

    localRecord.material = geometryNode->m_material;

set unconditionally after the recursive call. So a hit that actually landed
on a *nested* child returned the parent's material. In the test scene the
child sphere is orange and its geometry-node parent is green, so before the
fix the child rendered green -- displaced *and* wearing the wrong material,
two independent defects with one symptom. The right rule is that the material
belongs to whichever `GeometryNode` owns the primitive that was hit, and
nobody above it gets to overwrite that.

**The fix.** Split the welded function into its three parts and let both node
types share them: `ToLocal` on the way in, `ToWorld` on the way out, and
`HitChildren` which does *not* transform at all, because its caller already
has and each child applies its own transform inside its own `IsHit`. The
transform is now applied exactly once per node by construction rather than by
everyone remembering not to. `GeometryNode::IsHit` also stopped reusing one
`HitRecord` across the primitive and the children -- they get separate
records now, which is what stopped the material leaking between them.

**What transfers.** Three things, none of them about raytracing:

1. **A function that does setup, work, and teardown cannot be called for the
   work alone.** The bug is not in any line of arithmetic -- every matrix
   here is correct. It is in a function boundary drawn in the wrong place.
   The fix is a decomposition, not a correction.
2. **Inheritance made the wrong call look like the right one.** If the helper
   had been a free function named `TransformIntersectRestore`, nobody would
   have called it from a node that had already transformed. `SceneNode::IsHit`
   reads as the generic case of what `GeometryNode::IsHit` specialises, and
   that resemblance is the entire trap.
3. **A latent bug is a bug with a deadline.** This one fires the first time
   anyone parents anything to a geometry node -- which is exactly what
   instancing in step 12 does. Found by reading it cost an afternoon; found
   by rendering it, mid-step-12, it would have looked like a broken instancing
   implementation and been debugged in the wrong file.

**Verification.** Two directions, and both are needed. *Unchanged where it
should be:* all five existing scenes render byte-identically across the fix,
which is what proves the refactor did not move anything that was already
right. *Changed where it should be:* a new equivalence pair,
`tests/scenes/nested_control.lua` and `nested_under_geometry.lua`, describes
the same picture two ways -- one child under a plain `gr.node`, the same
child under a `GeometryNode` carrying the same translate. They must come out
identical; before the fix they differed by 1265 bytes. Byte equality is the
honest bar here, because the two scenes are the same picture, so any
difference at all is the bug. Guarded by
`tests/render_test.cc`, suite `render/scene-graph`.

**Open items before this ships as a post.**

- The 1265-byte figure is what the fix commit recorded, and it is a raw byte
  count. Re-take it through the current `Image` helper as *pixels differing*
  and *max channel delta*, which is the unit every other measurement in these
  posts uses.
- **The broken image is recoverable, which is rare.** The standing rule here
  is to screenshot the failure before fixing it, because it is gone forever
  afterwards. Not this time: the bug is deterministic and the revert is two
  functions, so rendering `nested_under_geometry.lua` against a reverted
  `SceneNode` reproduces the wrong picture exactly. Do that once and put it in
  `docs/images/` -- side by side with the control, it is the whole post in one
  frame, and it is the only hero image this story can have.

---

### The caustic you cannot render, and the two reasons why

**What was observed.** A correct dielectric -- Snell, TIR, exact Fresnel, η²
scaling, every one of them under test -- and no caustic. `glass_spheres.lua`
renders a glass sphere that refracts the scene behind it perfectly and casts
nothing onto the floor beneath it at any sample count.

**What the plan assumed.** That caustics were a *sampling* problem. The roadmap
had carried a standing warning for weeks: Russian roulette kills paths in
proportion to throughput, a glass path spends several bounces before it
delivers anything, so caustics are the paths roulette cuts first -- *if they
look sparse, raise `kRrStartDepth` before doubting the BSDF*.

**Why that is wrong.** Measured, not argued. Rebuilt with `kRrStartDepth` at 8
instead of 3, the same 512 spp render of the same scene gives a core/floor
ratio of 1.98× either way, floor noise of 12.2% either way, and the same frame
time. Roulette was never touching these paths, and the reason is one line:

    q = min(0.95, max(throughput))

Roulette kills **dim** paths. A caustic path is a bright one -- floor albedo
0.75, two dielectric branches weighing about 1 -- so `q` sits near 0.75 and the
path survives. The advice had the direction of the effect backwards.

**The real reason, which is about the light source and not the material.**
A caustic needs a *concentrated* source, and of the three this renderer offers,
two cannot carry one at all:

1. **A point light cannot.** `RayTraceRgb`'s crude NEE loop casts a shadow ray
   from the hit point to the light and skips the light if anything is in the
   way. A dielectric is "anything". So glass in front of a point light produces
   a **shadow** -- the caustic path is exactly the one the occlusion test throws
   away. This is not a bug to fix; recovering it needs photon mapping or
   bidirectional tracing, neither of which is anywhere in the plan.
2. **A uniform environment cannot**, and the proof is the furnace test's own
   argument turned around: refraction redistributes uniform radiance into
   uniform radiance, so the focus carries no more energy than the floor beside
   it. The flat sky in `glass_spheres.lua` makes a caustic *invisible by
   construction*. Nothing was broken.
3. **A small bright region in a lat-long map can**, because BSDF sampling can
   reach it: floor → diffuse bounce → glass → two refractions → sun.

So `assets/scenes/caustic.lua` exists to make the third case: a 4°-radius sun
in a generated environment map, a glass ball at `ior = 1.5` floating 0.3 above
a diffuse floor. A ball lens focuses at `nR / (2(n-1))` = 0.75 from its centre,
which puts the focus at `y = -0.45` against a floor at `-0.5` -- close enough
that the spot is a point rather than a smear. The measurement across the focal
row:

    open floor        74.7
    shadow annulus    60.9     82% of floor
    caustic core     147.7    1.98x floor, 2.43x annulus

Dark ring, bright core. `docs/images/refraction/step4-caustic.png`.

**What transfers.**

1. **"It looks wrong" and "it cannot look right" are different diagnoses, and
   the second one is not a bug.** Weeks of standing advice pointed at the
   renderer's termination heuristic. The actual answer was that two of the
   three scene configurations available made the phenomenon unobservable in
   principle. No amount of tuning finds that; only asking *what would have to
   be true for this to be visible* does.
2. **A test's blind spot travels.** The furnace is blind to refraction because
   uniform radiance in gives uniform radiance out. That is a documented
   property of the *test* -- and it turns out to be a property of any uniformly
   lit *scene*, which is why the demo scene could never have worked. The same
   sentence explains a test limitation and a rendering limitation.
3. **A prediction that survives long enough stops being read as a prediction.**
   The roulette warning was written before the dielectric existed and was
   restated every time the section was edited. It was never measured until it
   was cheap to measure -- one constant, one rebuild, one render, about four
   minutes -- and it was wrong.

**Open items before this ships as a post.**

- The noise floor is 12.2% at 512 spp, because the sun subtends 0.0153 sr and a
  cosine-weighted bounce finds it 0.49% of the time. That number is the
  argument for next event estimation (step 10, deferred) and would make a clean
  before/after pair if step 10 is ever built. Re-render then.
- ~~The environment map is generated by a throwaway script.~~ Done:
  `scripts/make_sun_sky.py` writes it, and regenerating from the script
  reproduces 74.7 / 60.9 / 147.7 exactly. A measurement whose input cannot be
  regenerated is not a measurement.

---

## Candidates

Already have the numbers or the story; not yet written up.

- **The portable engine and the unportable distribution.** *(Fixed; the
  numbers below are the before, and the write-up has its own ending now.)*
  Found while checking that the Google style pass changed nothing:
  the GCC build matched its baseline exactly, the MSVC build of the same
  source did not. On `simple.lua` at 256x256, 8.1% of pixels differ and some
  by a full channel -- too large for rounding drift. The cause is one line:
  `Rng` draws through `std::uniform_real_distribution`, whose *algorithm* the
  standard never specifies, so libstdc++ and MSVC's STL return different
  sequences from an identically seeded `std::mt19937`. The engine is portable;
  the distribution is not. Every other determinism guarantee in the renderer
  is intact -- same seed, same thread count, same scanline bands -- which is
  what makes it a good story: the one non-deterministic thing is the piece
  that looks most like library boilerplate. The fix is to transform the
  engine's output directly and stop using the distribution, but it changes
  every render this project has produced, so it wants to be a deliberate
  commit rather than a drive-by. Note the deferred `double` entry above
  assumed this claim still held; it did not.

  **The ending.** `Rng::Next` now takes the top 24 of mt19937's 32 bits --
  exactly a float's mantissa -- and scales by 2^-24, which is exact, so
  nothing rounds and the result can never reach 1. That took `simple.lua`
  from 8.07% of pixels disagreeing (max channel delta 255) to 0.154% (max
  173), and eight of the ten verification scenes now match byte for byte.
  Two things make it a better story than "library was wrong". First, MSVC's
  output did not move at all: MSVC was already computing that formula, and
  libstdc++ was the one doing something else, so the "portable" side was
  whichever one you happened to test on. Second, the FMA theory was wrong
  and worth showing as wrong -- `-ffp-contract=off` changed nothing, because
  the default `-march=x86-64` has no FMA instruction to contract into. The
  flag stayed anyway, as a guard for anyone who builds with `-march=native`.
  What remains is 101 pixels in `simple.lua` and one pixel in
  `nonhier2.lua`: a float comparison in the sampler landing on either side
  of a boundary, one build taking a rejection the other does not, and that
  pixel's sample sequence desynchronising from there. Different class of
  problem, and the honest end of the post is that it is still open.
- **Two bugs that are invisible in the build that has them.** The camera
  basis was mirrored — `u = cross(up, view)` is screen *left*, `v` is screen
  *down* — and `RenderBand` cancelled both by stepping `(w - x)` and `+y` from
  a top-right corner, so the image came out upright and nothing looked wrong
  for the life of the project. Underneath it, the pixel grid sampled pixel
  *corners*: no `+0.5`, so the frame sat half a pixel out in both axes. Neither
  shows in a render you can look at. Both show immediately once you pick the
  right probe.

  For the half-pixel, the probe is a scene built mirror-symmetric about both
  screen axes, which correct registration must render symmetrically. Mean
  mirror difference, before and after, at two sample counts:

      spp     L-R asym          T-B asym
      400     0.622 -> 0.219    0.623 -> 0.217
      6400    0.592 -> 0.054    0.593 -> 0.053

  16x the samples barely moves the old numbers and drops the new ones by 4x
  (= 1/sqrt(16)). That is the whole argument in one table: a systematic bias
  does not average away, Monte Carlo noise does. For the focal plane, the
  probe is a *deliberately wrong build* — swap the one divisor in
  `ThinLensRay` from `dot(pin_dir, w_vec)` to `length(pin_dir)`, render, revert
  — which turns a flat focal surface into a sphere around the eye and
  photographs the difference: seven identical spheres at one axial distance
  hold 1.00 of their sharpness at frame centre and 0.68 at the edges.
  `docs/images/depth-of-field/step5-focal-plane-flat.png` and `-curved.png`. The reusable
  lesson is the method, not the bugs: when a defect cannot be seen, either
  construct an invariant it must violate, or build the wrong version on
  purpose and diff.
- **Instrument the path you are about to delete.** The step 8 "before"
  number was wall-clock only, because `g_triangles_tested` was incremented
  inside `BVH::Traverse` and the tree does not exist yet — so on the linear
  scan it read zero. Once the tree lands, that measurement is gone for good.
  Adding one atomic add per scan first gives the real headline: **3.26
  billion** triangle tests for `macho-cows` at 256x256 and 1 spp, which is
  **49,815 per pixel**. The counter costs nothing measurable; the
  uninstrumented build actually timed *slower*. Which is the second half of
  the story — the same uninstrumented binary measures ~3960 ms today against
  the 3490 ms recorded on 13 September, so the machine moved 7% while the
  code stood still. A speedup claim measured against a number from another
  day is not a measurement. Re-take the before alongside the after, or do not
  quote a ratio.
- **The counter that cost five times what it counted.** Counting traversal
  work into locals and doing one `fetch_add` per counter per call sounds
  cheap. On `macho-cows` (1 spp, 20 threads) the BVH frame took ~225 ms with
  those adds and ~36 ms without them. Every thread hitting the same cache
  line once per ray costs more than the ray's whole traversal. Replacing the
  `std::vector` stack with a fixed array changed nothing (~238 ms), which is
  how the cause was isolated. The fix: a `thread_local` tally that each
  render thread adds to the shared counters once, when its band ends: ~51 ms.
  This pairs with the entry below, where one add per scan measured free: the
  cost depends on how much work sits between adds, not on the number of adds.
  The leftover cost was then measured interleaved: ~17-20% of the render
  (`macho-cows` 48.0 vs 39.4 ms, `cornell_box` 2960 vs 2462 ms). A build that
  kept the per-node increments but never touched the `thread_local` ran as
  fast as no counting. So the increments are free, and the cost is MinGW's
  emulated TLS lookup, paid once per traversal call. The resolution was to
  stop counting by default: `RT_STATS=1` turns counting on, timed runs leave
  it off, and counts come from separate runs, which works because they are
  deterministic.

  **The second bug, hiding in the fix.** The first version of that fix
  published from the `thread_local`'s destructor at thread exit. Four runs
  agreed, so it looked done. Thirty runs later, 18 were wrong: some came up
  short, and some were off by multiples of 2^32 (a triangle count of
  -4,294,474,152), as if freed memory had been read. MinGW emulates TLS, and
  its thread-exit destructors are not reliable. An explicit flush call at the
  end of `RenderBand` gave 30 of 30 identical. The lesson is the sample
  size: four agreeing runs say nothing about a race.
- **`std::call_once` was a fifth of the render.** The first profile of
  `macho-cows`, with counting off, put 18-22% of worker time in
  `pthread_spin_lock`, `pthread_getspecific`, `__emutls_get_address` and
  `pthread_once`. No code in the render path asked for any of them. The
  caller was `NonhierBox::IsHit`, which ran `std::call_once` on every test to
  build its 12-triangle mesh lazily. On MinGW, libstdc++ routes every
  `call_once` through emulated TLS and `pthread_once`, initialised or not.
  The scene has twelve boxes and every ray asks all of them. Building the
  mesh in the constructor took 1 spp from 37.6 to 30.4 ms and 64 spp from
  1770 to 1242 ms (interleaved, faster in every round, images
  byte-identical). This is the third MinGW TLS cost in one day, after the
  counter flush and the counter publish. The profiler was a 120-line sampler,
  because nothing on the machine could read MinGW symbols: that is part of
  the story.
- **The 372x background copy** -- 28,316 ms -> 76 ms, byte-identical output.
  Measurement, root cause, and the proof that nothing changed.
- **`i < loopMAX < 4`** -- a chained comparison that is always true, so the
  rejection loop ran unbounded and accidentally implemented the textbook
  algorithm. Correct output, two GCC warnings, unreachable fallback.
- **Per-ray heap allocation** in `Sphere` / `Cube` / `NonhierBox`.
- **Shared `rand()` -> per-thread `std::mt19937`** -- a correctness and
  contention story, not just a speed one.
- **The DoF/AA double-count** that the `.1 *` fudge factor was hiding.
- **The epsilon that rounded to nothing** -- every furnace sphere came out at
  0.42x its environment at once, while transmission was being added, so it read
  as a dielectric bug. It was in the sphere intersector. `kEpsilon` is `1e-6`
  absolute, but one float ULP at the furnace sphere's `z = -500` is `3e-5`:
  `hit_point + N * kEpsilon` rounded straight back to `hit_point`, so every
  scattered ray restarted exactly on the surface it had just left. `C` was then
  sign-random noise -- 49.1% of surface points read as *inside*, 44.3% took the
  far root and tunnelled through the sphere. Scaling the offset to `|P|` takes
  both to 0.0%. Hero image: the grey furnace square with a darker disc in it.
  - **Deferred: carrying the renderer in `double`.** Also fixes it outright
    (0.0% at a flat `1e-6`) and would let the simpler `C < 0` inside-test
    stand. Not done -- it is a type change across `Ray`, `HitRecord`, the BSDF
    interface and `Framebuffer`, it doubles BVH traversal memory traffic in the
    hot loop, and it would widen the GCC/MSVC render gap that `Rng::Next`
    narrowed to 0.154%. Note that it raises the threshold rather than removing
    it, where the scaled offset is scale-invariant. Revisit only if a scene
    needs detail finer than ~1e-7 of its own extent, where float cannot hold
    the geometry at all.
- **The OBJ reader that dropped every mesh after its first face.** It read
  three bare integers per face (`ifs >> s1 >> s2 >> s3`). On
  `f 1/1/1 2/2/1 3/3/1` the first read takes 1 and stops at the slash; the
  next fails and, since C++11, writes 0. `0 - 1` on a `size_t` wraps to
  18446744073709551615, one garbage triangle is pushed, and failbit ends the
  loop, so the rest of the mesh silently vanishes. Rendering then indexed
  `vertices_` far out of bounds, which crashed or not depending on heap
  layout. Fixed by reading a line at a time and range-checking every index.

---

## Planned

Posts decided on before the work exists. Capture as it happens, by the same
rules as the parts above: images into `docs/images/`, the broken one first.

### From Lua and OBJ to Blender: making a real DCC the scene editor

*Decided 6 October 2026. Scheduled 24 November: step 7 and the add-on run
25 November to 17 December, and the draft is due 18 December (see "Revised 24
November" at the top).*

**Why this one, for visibility.** It is the post a creative-tools team reads
as "this person can plug a renderer into the tools artists actually use".
Every other part is about the renderer's insides; this one is about the
renderer meeting a real pipeline. It also has the clearest before-and-after of
the series: today a scene is hand-written Lua plus OBJ files carrying
positions and nothing else; afterwards it is a scene built in Blender,
exported as one `.glb`, rendered here.

**The hook.** The same shot, framed twice: once in Blender's viewport, once
from this renderer reading Blender's export, side by side. Matching them is
the whole post.

**Capture while doing step 7:**

- **The before.** A Lua scene that places an OBJ by hand, next to the Blender
  scene it is trying to be — what writing camera, transforms and materials in
  text costs.
- **The first wrong render.** glTF is Y-up and Blender is Z-up; the exporter
  converts by default, so the classic first failure is a scene rotated 90°
  (converted twice or not at all). Screenshot it before fixing it.
- **The camera match** — the first milestone: one cube and one camera,
  checked against Blender's framing. A pixel-difference figure, not "looks
  right".
- **The material mapping**, as a stated decision: glTF's PBR
  metallic-roughness onto Lambertian, Blinn-Phong, metal and dielectric —
  what maps, what is lost, and why.
- **Why glTF and cgltf** (OBJ has no hierarchy, cameras, lights or tangents;
  cgltf is one header and decodes no images), from ROADMAP step 7.
- **What stays Lua, and why** — tests and animation need exact, versioned
  scenes; Blender is for exploration.

- **The add-on's first F12:** this renderer picked from Blender's Render
  Engine dropdown, next to Cycles, and its image inside Blender's render
  window. Screenshot the flat-colour version (B1) too: it's the plumbing
  shown with nothing else in the way.

**The ending, now in scope:** the [Blender render-engine
add-on](ROADMAP.md#blender-render-engine-add-on). It was the possible sequel,
and it's now planned for the same window, so the post can end on F12 inside
Blender. If it runs long, the add-on becomes a sequel again. A talk version is
a Quarto + Reveal.js deck (see *Slides*).
