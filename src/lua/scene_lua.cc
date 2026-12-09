// Lua bindings for the scene description language.
//
// A scene file is a Lua script. This file defines the `gr` table it calls
// into: constructors for nodes, materials and lights, methods on a node for
// transforms and parenting, and the render entry point. Two luaL_Reg tables
// near the bottom register them, and run_lua drives the interpreter.
//
// The C API talks through a stack, so every lua_/luaL_ call pushes, reads or
// pops it, and each binding returns how many values it left there for Lua.
// The luaL_ functions come from lauxlib, a convenience layer over the core
// API. Those that "check" an argument raise a Lua error and do NOT return on
// failure -- there is no error branch to write after one.
//
// Reference: the Lua 5.3 manual, https://www.lua.org/manual/5.3/
//
// Derived from the University of Waterloo CS488 course framework (2005).

#include "lua/scene_lua.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <map>
#include <memory>
#include <new>
#include <string>
#include <utility>
#include <vector>

#include "lua/lua488.h"

#include "core/log.h"
#include "core/tone_map.h"
#include "geometry/gltf.h"
#include "geometry/mesh.h"
#include "geometry/primitive.h"
#include "render/aperture.h"
#include "render/renderer.h"
#include "scene/geometry_node.h"
#include "scene/joint_node.h"
#include "scene/light.h"
#include "scene/material.h"
#include "scene/texture.h"

typedef std::map<std::string, Mesh*> MeshMap;
static MeshMap mesh_map;

// Uncomment the following line to enable debugging messages
// #define GRLUA_ENABLE_DEBUG

#ifdef GRLUA_ENABLE_DEBUG
#define GRLUA_DEBUG(x)   \
  do {                   \
    LOG_TRACE(LUA) << x; \
  } while (0)
#define GRLUA_DEBUG_CALL            \
  do {                              \
    LOG_TRACE(LUA) << __FUNCTION__; \
  } while (0)
#else
#define GRLUA_DEBUG(x) \
  do {                 \
  } while (0)
#define GRLUA_DEBUG_CALL \
  do {                   \
  } while (0)
#endif

// Lua allocates the userdata; C++ owns whatever it points at. Lua runs no
// constructors or destructors, and the scene must outlive the interpreter so
// it can still be rendered after parsing -- so each userdata holds nothing but
// a pointer, and closing Lua loses only that pointer.
struct GrNodeUd {
  SceneNode* node;
};

struct GrMaterialUd {
  Material* material;
};

struct GrLightUd {
  Light* light;
};

// The one handle that owns: materials share a texture by shared_ptr, so Lua
// holds a reference too, and its __gc drops only that one.
struct GrTextureUd {
  std::shared_ptr<Texture> texture;
};

// Useful function to retrieve and check an n-tuple of numbers.
template <typename T>
void GetTuple(lua_State* state, int arg, T* data, int n) {
  luaL_checktype(state, arg, LUA_TTABLE);
  luaL_argcheck(state, lua_rawlen(state, arg) == static_cast<size_t>(n), arg,
                "N-tuple expected");
  for (int i = 1; i <= n; i++) {
    lua_rawgeti(state, arg, i);
    data[i - 1] = static_cast<T>(luaL_checknumber(state, -1));
    lua_pop(state, 1);
  }
}

// Read three consecutive numeric arguments as a vector. Kept separate from
// get_tuple because these arrive as loose arguments, not inside a table.
static glm::vec3 GetVec3Args(lua_State* state, int arg) {
  const double x = luaL_checknumber(state, arg);
  const double y = luaL_checknumber(state, arg + 1);
  const double z = luaL_checknumber(state, arg + 2);

  return glm::vec3(x, y, z);
}

// Wrap a node in the userdata Lua holds and stamp it with the gr.node
// metatable, which is what luaL_checkudata later matches against. Shared tail
// of every node constructor, the way push_material is for materials.
static int PushNode(lua_State* state, SceneNode* node) {
  GrNodeUd* data =
      static_cast<GrNodeUd*>(lua_newuserdata(state, sizeof(GrNodeUd)));
  data->node = node;

  luaL_getmetatable(state, "gr.node");
  lua_setmetatable(state, -2);

  return 1;
}

// gr.node(name) -- a bare transform node, the scene graph's interior
extern "C" int GrNodeCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);

  return PushNode(state, new SceneNode(name));
}

// gr.joint(name, {min, init, max}, {min, init, max})
extern "C" int GrJointCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);

  double x[3], y[3];
  GetTuple(state, 2, x, 3);
  GetTuple(state, 3, y, 3);

  JointNode* node = new JointNode(name);
  node->SetJointX(x[0], x[1], x[2]);
  node->SetJointY(y[0], y[1], y[2]);

  return PushNode(state, node);
}

// gr.sphere(name) -- unit sphere at the origin, placed by node transforms
extern "C" int GrSphereCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);

  return PushNode(state, new GeometryNode(name, new Sphere()));
}

// gr.cube(name) -- unit cube at the origin, placed by node transforms
extern "C" int GrCubeCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);

  return PushNode(state, new GeometryNode(name, new Cube()));
}

// gr.nh_sphere(name, {x, y, z}, radius [, {x1, y1, z1}]) -- position baked
// into the primitive. The optional fourth argument is where the sphere's
// centre is at the end of the shutter; giving it turns on motion blur.
extern "C" int GrNhSphereCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);

  glm::vec3 pos;
  GetTuple(state, 2, &pos[0], 3);

  double radius = luaL_checknumber(state, 3);

  if (lua_isnoneornil(state, 4)) {
    return PushNode(state,
                    new GeometryNode(name, new NonhierSphere(pos, radius)));
  }
  glm::vec3 pos1;
  GetTuple(state, 4, &pos1[0], 3);
  SetMotionBlur(true);
  return PushNode(state,
                  new GeometryNode(name, new NonhierSphere(pos, pos1, radius)));
}

// gr.nh_box(name, {x, y, z}, size) -- position baked into the primitive
extern "C" int GrNhBoxCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);

  glm::vec3 pos;
  GetTuple(state, 2, &pos[0], 3);

  double size = luaL_checknumber(state, 3);

  return PushNode(state, new GeometryNode(name, new NonhierBox(pos, size)));
}

// gr.box(name, {ax, ay, az}, {bx, by, bz}) -- the axis-aligned box between
// two opposite corners, in either order, hit by one slab test
extern "C" int GrBoxCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);
  glm::vec3 a;
  glm::vec3 b;

  GetTuple(state, 2, &a[0], 3);
  GetTuple(state, 3, &b[0], 3);

  return PushNode(state, new GeometryNode(name, new Box(a, b)));
}

// gr.quad(name, {qx, qy, qz}, {ux, uy, uz}, {vx, vy, vz})
// q - point on the plane for quad
// u - vector pointing in one direction
// v - vector pointing in the other
extern "C" int GrQuadCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);
  glm::vec3 q;
  glm::vec3 u;
  glm::vec3 v;

  GetTuple(state, 2, &q[0], 3);
  GetTuple(state, 3, &u[0], 3);
  GetTuple(state, 4, &v[0], 3);

  return PushNode(state, new GeometryNode(name, new Quad(q, u, v)));
}

// A subtree seen as one primitive, so a medium can be bounded by anything a
// scene can build: a sphere, a box of quads, either under transforms.
class NodeBoundary : public Primitive {
 public:
  explicit NodeBoundary(SceneNode* node) : node_(node) {}
  bool IsHit(Ray& ray, float t0_float, float t1_float,
             HitRecord& hit) override {
    return node_->IsHit(ray, t0_float, t1_float, hit);
  }
  AABB Bounds() const override { return node_->Bounds(); }

 private:
  SceneNode* node_;
};

// gr.constant_medium(name, boundary, density) -- smoke filling `boundary`,
// a node built for it and never added to the scene. Give the medium a
// gr.isotropic or gr.anisotropic. Density is per unit length in the medium
// node's space: scale the boundary to reshape it, not the medium node.
extern "C" int GrConstantMediumCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);
  GrNodeUd* boundary =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 2, "gr.node"));
  const double density = luaL_checknumber(state, 3);
  luaL_argcheck(state, density > 0.0, 3,
                "gr.constant_medium: density must be > 0");

  return PushNode(
      state,
      new GeometryNode(
          name, new ConstantMedium(
                    std::make_unique<NodeBoundary>(boundary->node), density)));
}

// gr.mesh(name, 'path/to/model.obj')
extern "C" int GrMeshCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);
  const char* obj_fname = luaL_checkstring(state, 2);

  std::string sfname(obj_fname);

  // Keyed by filename so a model shared by several nodes is parsed once.
  auto i = mesh_map.find(sfname);
  Mesh* mesh = nullptr;

  if (i == mesh_map.end()) {
    mesh = new Mesh(obj_fname);
    mesh_map[sfname] = mesh;
  } else {
    mesh = i->second;
  }

  return PushNode(state, new GeometryNode(name, mesh));
}

// gr.gltf(name, 'path/to/scene.glb')
// Every triangle in the file, flattened to world space, with the file's own
// materials. A file with one material gives a geometry node, so set_material
// can replace it; with more, a plain node holding one child for each. A file
// that fails to load stops the scene with the loader's reason.
extern "C" int GrGltfCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const char* name = luaL_checkstring(state, 1);
  const std::string path = luaL_checkstring(state, 2);

  std::vector<GltfTriangles> parts;
  std::string error;
  if (!LoadGltfTriangles(path, &parts, &error)) {
    return luaL_error(state, "gr.gltf: %s", error.c_str());
  }

  SceneNode* group = parts.size() == 1 ? nullptr : new SceneNode(name);
  for (GltfTriangles& part : parts) {
    LOG_DEBUG(kGeom) << "gltf " << path << ": " << part.vertices.size()
                     << " verts, " << part.faces.size() << " faces";
    const bool is_glass =
        dynamic_cast<DielectricMaterial*>(part.material) != nullptr;
    GeometryNode* node = new GeometryNode(
        name,
        new Mesh(std::move(part.vertices), std::move(part.faces),
                 std::move(part.normals), std::move(part.uvs), is_glass),
        part.material);
    if (part.emission != glm::vec3(0.0f)) {
      node->SetEmission(std::make_shared<SolidColor>(part.emission));
    }
    if (group == nullptr) return PushNode(state, node);
    group->AddChild(node);
  }
  return PushNode(state, group);
}

// eye, view, up, fov = gr.gltf_camera('path/to/scene.glb')
// The file's first camera, in world space, ready for gr.render's eye, view,
// up and fov. fov is in degrees, like the one gr.render takes.
extern "C" int GrGltfCameraCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const std::string path = luaL_checkstring(state, 1);
  GltfCamera camera;
  std::string error;
  if (!LoadGltfCamera(path, &camera, &error)) {
    return luaL_error(state, "gr.gltf_camera: %s", error.c_str());
  }
  for (const glm::vec3& v : {camera.eye, camera.view, camera.up}) {
    lua_createtable(state, 3, 0);
    for (int k = 0; k < 3; ++k) {
      lua_pushnumber(state, v[k]);
      lua_rawseti(state, -2, k + 1);
    }
  }
  lua_pushnumber(state, camera.fovy_degrees);
  return 4;
}

static int PushLight(lua_State* state, const Light& light) {
  GrLightUd* data =
      static_cast<GrLightUd*>(lua_newuserdata(state, sizeof(GrLightUd)));
  data->light = new Light(light);

  luaL_newmetatable(state, "gr.light");
  lua_setmetatable(state, -2);

  return 1;
}

// lights = gr.gltf_lights('path/to/scene.glb')
// The file's point, spot and directional lights, as the list gr.render's
// lights field takes. Export from Blender with Lighting Mode: Unitless.
extern "C" int GrGltfLightsCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const std::string path = luaL_checkstring(state, 1);
  std::vector<Light> lights;
  std::string error;
  if (!LoadGltfLights(path, &lights, &error)) {
    return luaL_error(state, "gr.gltf_lights: %s", error.c_str());
  }
  lua_newtable(state);
  for (size_t k = 0; k < lights.size(); ++k) {
    PushLight(state, lights[k]);
    lua_rawseti(state, -2, static_cast<lua_Integer>(k) + 1);
  }
  return 1;
}

// gr.light({x,y,z}, {r,g,b} [, {const, linear, quadratic}])
// Falloff defaults to {1, 0, 0} -- no attenuation -- when omitted.
extern "C" int GrLightCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  const bool has_falloff = !lua_isnoneornil(state, 3);

  Light l;

  double col[3];
  GetTuple(state, 1, &l.position[0], 3);
  GetTuple(state, 2, col, 3);
  l.colour = glm::vec3(col[0], col[1], col[2]);

  if (has_falloff) {
    GetTuple(state, 3, l.falloff, 3);
  } else {
    l.falloff[0] = 1.0;
    l.falloff[1] = 0.0;
    l.falloff[2] = 0.0;
  }

  return PushLight(state, l);
}

// gr.area_light({x,y,z}, {ux,uy,uz}, {vx,vy,vz}, {r,g,b})
// The parallelogram with one corner at the first point and sides u and v,
// giving off radiance {r,g,b} toward cross(u, v) and nothing from its back.
// Unlike a quad with node:set_emission it has no geometry: the camera never
// sees it and it casts no shadow, and every diffuse hit aims a shadow ray at
// it.
extern "C" int GrAreaLightCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  Light l;
  l.type = Light::Type::kArea;
  GetTuple(state, 1, &l.position[0], 3);
  GetTuple(state, 2, &l.edge_u[0], 3);
  GetTuple(state, 3, &l.edge_v[0], 3);
  GetTuple(state, 4, &l.colour[0], 3);
  luaL_argcheck(state, glm::length(glm::cross(l.edge_u, l.edge_v)) > 0.0f, 2,
                "the sides must span an area");

  return PushLight(state, l);
}

// Render a scene. `lights` may be empty -- ambient/background is enough to
// light a scene on its own. An output ending in .pfm also gets a .png beside
// it, from the same render.
extern "C" int GrRenderCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* root = static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));

  const char* filename = luaL_checkstring(state, 2);

  int width = static_cast<int>(luaL_checknumber(state, 3));
  int height = static_cast<int>(luaL_checknumber(state, 4));

  glm::vec3 eye;
  glm::vec3 view, up;

  GetTuple(state, 5, &eye[0], 3);
  GetTuple(state, 6, &view[0], 3);
  GetTuple(state, 7, &up[0], 3);

  double fov = luaL_checknumber(state, 8);

  double ambient_data[3];
  GetTuple(state, 9, ambient_data, 3);
  glm::vec3 ambient(ambient_data[0], ambient_data[1], ambient_data[2]);

  luaL_checktype(state, 10, LUA_TTABLE);
  int light_count = int(lua_rawlen(state, 10));

  std::list<Light*> lights;
  for (int i = 1; i <= light_count; i++) {
    lua_rawgeti(state, 10, i);
    GrLightUd* ldata = (GrLightUd*)luaL_checkudata(state, -1, "gr.light");

    lights.push_back(ldata->light);
    lua_pop(state, 1);
  }

  // Arguments 11-16 are the optional render settings, always appended by the
  // gr.render shim. -1 means the scene asked for no number and what is set
  // already stands; the aperture is a name instead, defaulting to 'disk'.
  const int samples = static_cast<int>(luaL_checknumber(state, 11));
  const int max_depth = static_cast<int>(luaL_checknumber(state, 12));
  const double defocus_angle = luaL_checknumber(state, 13);
  const double focus_dist = luaL_checknumber(state, 14);
  const int lens_samples = static_cast<int>(luaL_checknumber(state, 15));
  const char* aperture_name = luaL_checkstring(state, 16);

  if (samples >= 1) SetSamplesPerPixel(samples);
  if (max_depth >= 1) SetMaxDepth(max_depth);

  if (defocus_angle >= 0.0) {
    // Checked here rather than in the shim: the names belong to the
    // aperture code, so one list stays authoritative.
    ApertureShape shape = ApertureShape::kDisk;
    if (!ApertureShapeFromName(aperture_name, &shape)) {
      return luaL_error(state,
                        "gr.render: unknown aperture '%s' -- expected "
                        "'disk', 'hexagon', 'star', 'heart' or 'crown'",
                        aperture_name);
    }

    // The defocus angle is the full apex angle of the cone running from a
    // point on the plane of focus back to the rim of the lens, so the lens
    // radius is the half-angle's tangent scaled by the focus distance. An
    // angle of 0 gives radius 0, which is the pinhole camera.
    const double radius =
        focus_dist * std::tan(glm::radians(defocus_angle * 0.5));
    SetLens(static_cast<float>(radius), static_cast<float>(focus_dist),
            lens_samples, shape);
  }

  const std::string output = filename;
  const bool pfm =
      output.size() > 4 && output.compare(output.size() - 4, 4, ".pfm") == 0;
  const std::string png =
      pfm ? output.substr(0, output.size() - 4) + ".png" : output;

  Image im(width, height);
  SetOutputPath(png);  // snapshots are always PNG
  Render(root->node, im, eye, view, up, fov, ambient, lights);
  if (!im.SavePng(png, GetToneMap()) || (pfm && !im.SavePfm(output))) {
    return luaL_error(state,
                      "gr.render: could not write output '%s' "
                      "(see log for details)",
                      filename);
  }

  return 0;
}

// Environment texture: a lat-long PNG sampled by ray direction, so it
// lights the scene as well as filling the background. Omit it, or pass
// an empty string, and `ambient` becomes a uniform environment instead.
//   gr.set_background('assets/textures/kh_stain_glass.png')
//   gr.set_background('')   -- uniform, for the furnace test
extern "C" int GrSetBackgroundCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  SetBackground(luaL_checkstring(state, 1));
  return 0;
}

// Write a progressive snapshot every N samples, named <out>_NNNNspp.png,
// so a convergence series can be produced in a single render.
//   gr.set_snapshot_interval(n);  0 disables
extern "C" int GrSetSnapshotIntervalCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  int n = static_cast<int>(luaL_checknumber(state, 1));
  luaL_argcheck(state, n >= 0, 1, "interval must be >= 0");

  SetSnapshotInterval(n);
  return 0;
}

// Reject any table key not in `allowed` (nullptr-terminated), so a typo'd
// field name is a load error instead of a silently-ignored default.
static void CheckKnownFields(lua_State* state, int arg, const char* what,
                             const char* const allowed[]) {
  lua_pushnil(state);
  while (lua_next(state, arg) != 0) {
    const char* k = (lua_type(state, -2) == LUA_TSTRING)
                        ? lua_tostring(state, -2)
                        : nullptr;
    bool known = false;
    for (int i = 0; allowed[i]; i++) {
      if (k && strcmp(k, allowed[i]) == 0) {
        known = true;
        break;
      }
    }
    if (!known)
      luaL_error(state, "%s: unknown field '%s'", what, k ? k : "(non-string)");
    lua_pop(state, 1);  // pop value, keep key
  }
}

// gr.set_tonemap{ operator = 'reinhard', exposure = 1.0,
//                 white_point = 4.0, srgb = true }
// operator: 'none' | 'reinhard' | 'reinhard-extended' | 'aces'. All fields
// optional; srgb = false writes a raw linear dump.
extern "C" int GrSetTonemapCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  tonemap::Config cfg;

  static const char* const kFields[] = {"operator", "exposure", "white_point",
                                        "srgb", nullptr};
  CheckKnownFields(state, 1, "gr.set_tonemap", kFields);

  lua_getfield(state, 1, "operator");
  if (!lua_isnil(state, -1)) {
    const char* op = luaL_checkstring(state, -1);
    if (strcmp(op, "none") == 0)
      cfg.op = tonemap::Operator::kNone;
    else if (strcmp(op, "reinhard") == 0)
      cfg.op = tonemap::Operator::kReinhard;
    else if (strcmp(op, "reinhard-extended") == 0)
      cfg.op = tonemap::Operator::kReinhardExtended;
    else if (strcmp(op, "aces") == 0)
      cfg.op = tonemap::Operator::kAces;
    else
      return luaL_error(state, "gr.set_tonemap: unknown operator '%s'", op);
  }
  lua_pop(state, 1);

  lua_getfield(state, 1, "exposure");
  if (!lua_isnil(state, -1))
    cfg.exposure = static_cast<float>(luaL_checknumber(state, -1));
  lua_pop(state, 1);

  lua_getfield(state, 1, "white_point");
  if (!lua_isnil(state, -1))
    cfg.white_point = static_cast<float>(luaL_checknumber(state, -1));
  lua_pop(state, 1);

  lua_getfield(state, 1, "srgb");
  if (!lua_isnil(state, -1)) cfg.encode_srgb = lua_toboolean(state, -1) != 0;
  lua_pop(state, 1);

  luaL_argcheck(state, cfg.exposure > 0.0f, 1, "exposure must be > 0");
  luaL_argcheck(state, cfg.white_point > 0.0f, 1, "white_point must be > 0");

  SetToneMap(cfg);
  return 0;
}

// Materials
//
// Every constructor returns the same userdata: the scene only ever handles
// a Material*, so set_material does not care which concrete class it was
// given. Adding a material is a constructor plus a row in grlib_functions.
//
//   gr.lambertian{ kd = {0.7, 0.3, 0.3} }
//   gr.blinn_phong{ kd = {...}, ks = {...}, shininess = 25 }
//   gr.material(kd, ks, shininess)        -- deprecated, positional
static int PushMaterial(lua_State* state, Material* material) {
  GrMaterialUd* data =
      static_cast<GrMaterialUd*>(lua_newuserdata(state, sizeof(GrMaterialUd)));
  data->material = material;

  luaL_newmetatable(state, "gr.material");
  lua_setmetatable(state, -2);

  return 1;
}

// Reads a 3-tuple out of field `name`. lua_gettop gives get_tuple an
// absolute index -- it indexes the stack after pushing, so a relative one
// would drift.
static void GetFieldTuple(lua_State* state, int arg, const char* name,
                          double* out) {
  lua_getfield(state, arg, name);
  luaL_argcheck(state, lua_istable(state, -1), arg, name);
  GetTuple(state, lua_gettop(state), out, 3);
  lua_pop(state, 1);
}

// Reflectance must be positive, and no more than all of the light that
// arrived. kd + ks <= 1 is what makes BlinnPhongMaterial energy-conserving
// -- it is the precondition the BSDF energy checks run under. It is sufficient,
// not necessary, so exceeding it is a warning rather than an error: the
// material may still conserve energy, but nothing guarantees it any more and
// bounces can gain light.
static void CheckReflectance(lua_State* state, int arg, const char* what,
                             const double* kd, const double* ks) {
  static const char* k_channel[3] = {"red", "green", "blue"};

  for (int i = 0; i < 3; i++) {
    const double sum = kd[i] + (ks ? ks[i] : 0.0);
    luaL_argcheck(state, kd[i] >= 0.0 && (!ks || ks[i] >= 0.0), arg,
                  "reflectance must be >= 0");
    if (sum > 1.0) {
      LOG_WARN(kLua) << what << ": " << k_channel[i] << " reflectance " << sum
                     << " > 1 -- not energy-conserving";
    }
  }
}

// Textures
//
//   gr.checkered{ scale = 0.32, yin = {0.2, 0.3, 0.1}, yang = {0.9, 0.9, 0.9} }
//   gr.lambertian{ kd = checkered }
//
// Lua runs no destructors, so __gc runs this one. Called once per userdata.
extern "C" int GrTextureGcCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrTextureUd* data =
      static_cast<GrTextureUd*>(luaL_checkudata(state, 1, "gr.texture"));
  data->~GrTextureUd();

  return 0;
}

static int PushTexture(lua_State* state, std::shared_ptr<Texture> texture) {
  void* memory = lua_newuserdata(state, sizeof(GrTextureUd));
  new (memory) GrTextureUd{std::move(texture)};

  if (luaL_newmetatable(state, "gr.texture")) {
    lua_pushcfunction(state, GrTextureGcCmd);
    lua_setfield(state, -2, "__gc");
  }
  lua_setmetatable(state, -2);

  return 1;
}

// Reads field `name` as a texture: a 3-tuple becomes a SolidColor, and a
// gr.texture is shared as it is. A reflectance tuple is held to <= 1; a
// radiance one only to >= 0, since a light brighter than 1 is normal.
static std::shared_ptr<Texture> GetFieldTexture(lua_State* state, int arg,
                                                const char* what,
                                                const char* name,
                                                bool is_radiance = false) {
  lua_getfield(state, arg, name);

  std::shared_ptr<Texture> texture;
  if (lua_istable(state, -1)) {
    double rgb[3];
    GetTuple(state, lua_gettop(state), rgb, 3);
    if (is_radiance) {
      luaL_argcheck(state, rgb[0] >= 0.0 && rgb[1] >= 0.0 && rgb[2] >= 0.0, arg,
                    "radiance must be >= 0");
    } else {
      CheckReflectance(state, arg, what, rgb, 0);
    }
    texture = std::make_shared<SolidColor>(glm::vec3(rgb[0], rgb[1], rgb[2]));
  } else {
    GrTextureUd* data =
        static_cast<GrTextureUd*>(luaL_testudata(state, -1, "gr.texture"));
    if (!data) {
      luaL_error(state, "%s: %s must be a 3-tuple or a gr.texture", what, name);
    }
    texture = data->texture;
  }

  lua_pop(state, 1);
  return texture;
}

// gr.checkered{ scale = 0.32, yin = {...}, yang = {...} }
//
// Cubes `scale` world units on a side, chosen by the hit point alone: yin
// where the cube's index sum is even, yang where it is odd. Each takes a
// colour or another texture.
extern "C" int GrCheckeredCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"scale", "yin", "yang", nullptr};
  CheckKnownFields(state, 1, "gr.checkered", kFields);

  lua_getfield(state, 1, "scale");
  const double scale = luaL_checknumber(state, -1);
  lua_pop(state, 1);
  luaL_argcheck(state, scale > 0.0, 1, "gr.checkered: scale must be > 0");

  std::shared_ptr<Texture> yin =
      GetFieldTexture(state, 1, "gr.checkered", "yin");
  std::shared_ptr<Texture> yang =
      GetFieldTexture(state, 1, "gr.checkered", "yang");

  return PushTexture(
      state, std::make_shared<CheckerTexture>(static_cast<float>(scale),
                                              std::move(yin), std::move(yang)));
}

// gr.uv_checkered{ columns = 16, rows = 8, yin = {...}, yang = {...} }
//
// A checkerboard painted in the surface's (u, v): `columns` cells around and
// `rows` from bottom to top. Each of yin and yang takes a colour or another
// texture. A surface that sets no (u, v) reads (0, 0) everywhere and comes
// out a single flat yin.
extern "C" int GrUVCheckeredCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"columns", "rows", "yin", "yang",
                                        nullptr};
  CheckKnownFields(state, 1, "gr.uv_checkered", kFields);

  lua_getfield(state, 1, "columns");
  const lua_Integer columns = luaL_checkinteger(state, -1);
  lua_pop(state, 1);
  lua_getfield(state, 1, "rows");
  const lua_Integer rows = luaL_checkinteger(state, -1);
  lua_pop(state, 1);
  luaL_argcheck(state, columns > 0 && rows > 0, 1,
                "gr.uv_checkered: columns and rows must be > 0");

  std::shared_ptr<Texture> yin =
      GetFieldTexture(state, 1, "gr.uv_checkered", "yin");
  std::shared_ptr<Texture> yang =
      GetFieldTexture(state, 1, "gr.uv_checkered", "yang");

  return PushTexture(state,
                     std::make_shared<UVCheckerTexture>(
                         static_cast<int>(columns), static_cast<int>(rows),
                         std::move(yin), std::move(yang)));
}

// gr.noise(scale)
//
// Grey Perlin noise, cut from space by the hit point. scale is optional
// (default 1) and multiplies the hit point before the lookup, so larger
// values mean smaller cells: gr.noise(4) repeats four times as often.
extern "C" int GrNoiseCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  const double scale = luaL_optnumber(state, 1, 1.0);
  return PushTexture(state,
                     std::make_shared<NoiseTexture>(static_cast<float>(scale)));
}

// gr.image_texture{ path = 'assets/textures/foo.png' }
//
// A PNG wrapped onto the surface's (u, v), nearest-neighbour. The path is
// relative to the working directory, like every other asset path. Textures
// are not in git, so a file that will not load is expected on a fresh clone:
// it warns and renders the grey-and-white placeholder checker, which no one
// mistakes for a real texture or for a lighting bug.
extern "C" int GrImageTextureCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"path", nullptr};
  CheckKnownFields(state, 1, "gr.image_texture", kFields);

  lua_getfield(state, 1, "path");
  const std::string path = luaL_checkstring(state, -1);
  lua_pop(state, 1);

  std::string error;
  std::shared_ptr<ImageTexture> texture = ImageTexture::Load(path, &error);
  if (!texture) {
    LOG_WARN(kLua) << "gr.image_texture: cannot load '" << path
                   << "': " << error << "; using the placeholder checker";
    return PushTexture(state, PlaceholderTexture());
  }
  return PushTexture(state, std::move(texture));
}

// gr.lambertian{ kd = {0.7, 0.3, 0.3} }, or kd = a gr.texture
extern "C" int GrLambertianCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"kd", nullptr};
  CheckKnownFields(state, 1, "gr.lambertian", kFields);

  return PushMaterial(state, new LambertianMaterial(GetFieldTexture(
                                 state, 1, "gr.lambertian", "kd")));
}

// gr.blinn_phong{ kd = {...}, ks = {...}, shininess = 25 }
extern "C" int GrBlinnPhongCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"kd", "ks", "shininess", nullptr};
  CheckKnownFields(state, 1, "gr.blinn_phong", kFields);

  double kd[3], ks[3];
  GetFieldTuple(state, 1, "kd", kd);
  GetFieldTuple(state, 1, "ks", ks);
  CheckReflectance(state, 1, "gr.blinn_phong", kd, ks);

  lua_getfield(state, 1, "shininess");
  const double shininess = luaL_checknumber(state, -1);
  lua_pop(state, 1);
  luaL_argcheck(state, shininess >= 0.0, 1, "shininess must be >= 0");

  return PushMaterial(
      state, new BlinnPhongMaterial(glm::vec3(kd[0], kd[1], kd[2]),
                                    glm::vec3(ks[0], ks[1], ks[2]), shininess));
}

// gr.mirror{ albedo = {1.0, 1.0, 1.0} }
//
// A perfect specular reflector -- a delta lobe, so unlike gr.lambertian and
// gr.blinn_phong there is no ks/shininess: every photon leaves in exactly
// one direction. gr.metal is the same lobe with a fuzz radius.
extern "C" int GrMirrorCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"albedo", nullptr};
  CheckKnownFields(state, 1, "gr.mirror", kFields);

  double albedo[3];
  GetFieldTuple(state, 1, "albedo", albedo);
  CheckReflectance(state, 1, "gr.mirror", albedo, 0);

  return PushMaterial(
      state, new MirrorMaterial(glm::vec3(albedo[0], albedo[1], albedo[2])));
}

// gr.metal{ albedo = {0.8, 0.8, 0.8}, fuzz = 0.3 }
//
// A reflector whose scattered direction is randomly perturbed around the
// mirror direction. fuzz 0 is a sharp reflection; fuzz 1 is the widest
// perturbation allowed, and anything outside [0, 1] is a scene error
// rather than something to clamp silently.
extern "C" int GrMetalCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"albedo", "fuzz", nullptr};
  CheckKnownFields(state, 1, "gr.metal", kFields);

  double albedo[3];
  GetFieldTuple(state, 1, "albedo", albedo);
  CheckReflectance(state, 1, "gr.metal", albedo, 0);

  lua_getfield(state, 1, "fuzz");
  const double fuzz = luaL_checknumber(state, -1);
  lua_pop(state, 1);
  luaL_argcheck(state, fuzz >= 0.0 && fuzz <= 1.0, 1,
                "gr.metal: fuzz must be in [0, 1]");

  return PushMaterial(
      state, new MetalMaterial(glm::vec3(albedo[0], albedo[1], albedo[2]),
                               static_cast<float>(fuzz)));
}

// gr.dielectric{ ior = 1.5}
//
extern "C" int GrDielectricCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"ior", nullptr};
  CheckKnownFields(state, 1, "gr.dielectric", kFields);

  lua_getfield(state, 1, "ior");
  const double ior = luaL_checknumber(state, -1);
  lua_pop(state, 1);

  return PushMaterial(state, new DielectricMaterial(static_cast<float>(ior)));
}

// gr.isotropic{ albedo = {0.8, 0.8, 0.8} }, or albedo = a gr.texture
//
// The inside of a gr.constant_medium: scatters equally in every direction,
// keeping `albedo` of the light and absorbing the rest.
extern "C" int GrIsotropicCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"albedo", nullptr};
  CheckKnownFields(state, 1, "gr.isotropic", kFields);

  return PushMaterial(state, new Isotropic(GetFieldTexture(
                                 state, 1, "gr.isotropic", "albedo")));
}

// gr.anisotropic{ albedo = {0.8, 0.8, 0.8}, g = 0 }, or albedo = a gr.texture
//
// gr.isotropic with a preferred direction: g is the mean cosine of the turn
// a scatter makes, > 0 forward, < 0 back. Only g = 0 is implemented so far.
extern "C" int GrAnisotropicCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;
  luaL_checktype(state, 1, LUA_TTABLE);

  static const char* const kFields[] = {"albedo", "g", nullptr};
  CheckKnownFields(state, 1, "gr.anisotropic", kFields);

  lua_getfield(state, 1, "g");
  const double g = luaL_checknumber(state, -1);
  lua_pop(state, 1);
  luaL_argcheck(state, g > -1.0 && g < 1.0, 1,
                "gr.anisotropic: g must be in (-1, 1)");
  luaL_argcheck(state, g == 0.0, 1,
                "gr.anisotropic: only g = 0 is implemented so far");

  return PushMaterial(
      state,
      new Anisotropic(GetFieldTexture(state, 1, "gr.anisotropic", "albedo"),
                      static_cast<float>(g)));
}

// Deprecated positional alias for gr.blinn_phong, kept so older scenes
// still load. Unlike the table constructors it cannot reject an unknown
// field, so extra arguments are silently discarded.
extern "C" int GrMaterialCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  double kd[3], ks[3];
  GetTuple(state, 1, kd, 3);
  GetTuple(state, 2, ks, 3);
  CheckReflectance(state, 1, "gr.material", kd, ks);

  const double shininess = luaL_checknumber(state, 3);
  luaL_argcheck(state, shininess >= 0.0, 3, "shininess must be >= 0");

  return PushMaterial(
      state, new BlinnPhongMaterial(glm::vec3(kd[0], kd[1], kd[2]),
                                    glm::vec3(ks[0], ks[1], ks[2]), shininess));
}

// Add a Child to a node
extern "C" int GrNodeAddChildCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* selfdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));
  GrNodeUd* childdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 2, "gr.node"));

  selfdata->node->AddChild(childdata->node);

  return 0;
}

// Set a node's Material
extern "C" int GrNodeSetMaterialCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* selfdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));

  // Every node shares the gr.node type, so "is this one geometry?" is a
  // question the metatable cannot answer and this cast has to.
  GeometryNode* self = dynamic_cast<GeometryNode*>(selfdata->node);
  luaL_argcheck(state, self != 0, 1, "Geometry node expected");

  GrMaterialUd* matdata =
      static_cast<GrMaterialUd*>(luaL_checkudata(state, 2, "gr.material"));

  self->SetMaterial(matdata->material);

  return 0;
}

// node:set_emission{ radiance = {4, 4, 4} }, or radiance = a gr.texture
//
// Makes the node's surface an area light, glowing with `radiance` from its
// front face. Its material still decides what it reflects: a black
// gr.lambertian reflects nothing, as a plain lamp should.
extern "C" int GrNodeSetEmissionCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* selfdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));
  GeometryNode* self = dynamic_cast<GeometryNode*>(selfdata->node);
  luaL_argcheck(state, self != nullptr, 1, "Geometry node expected");

  luaL_checktype(state, 2, LUA_TTABLE);
  static const char* const kFields[] = {"radiance", nullptr};
  CheckKnownFields(state, 2, "node:set_emission", kFields);

  self->SetEmission(GetFieldTexture(state, 2, "node:set_emission", "radiance",
                                    /*is_radiance=*/true));

  return 0;
}

// node:set_sampled(true)
//
// With RT_MIXTURE=1, half of each diffuse bounce aims at the lamps; this adds
// the node's shape to what it aims at, though the shape gives off no light.
// Worth it for glass that focuses a lamp into a caustic. Quads and spheres
// only. Lamps are aimed at already.
extern "C" int GrNodeSetSampledCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* selfdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));
  GeometryNode* self = dynamic_cast<GeometryNode*>(selfdata->node);
  luaL_argcheck(state, self != nullptr, 1, "Geometry node expected");
  luaL_checktype(state, 2, LUA_TBOOLEAN);

  self->sampled = lua_toboolean(state, 2) != 0;

  return 0;
}

// node:Scale(x, y, z)
extern "C" int GrNodeScaleCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* selfdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));

  selfdata->node->Scale(GetVec3Args(state, 2));

  return 0;
}

// node:Translate(x, y, z)
extern "C" int GrNodeTranslateCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* selfdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));

  selfdata->node->Translate(GetVec3Args(state, 2));

  return 0;
}

// node:Rotate('x'|'y'|'z', degrees)
extern "C" int GrNodeRotateCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* selfdata =
      static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));

  const char* axis_string = luaL_checkstring(state, 2);
  luaL_argcheck(state, std::strlen(axis_string) == 1, 2,
                "Single character expected");

  char axis = std::tolower(axis_string[0]);
  luaL_argcheck(state, axis >= 'x' && axis <= 'z', 2, "Axis must be x, y or z");

  double angle = luaL_checknumber(state, 3);

  selfdata->node->Rotate(axis, static_cast<float>(angle));

  return 0;
}

// __gc for gr.node. Clears the pointer without deleting the node: the scene
// has to outlive the interpreter, so C++ keeps ownership and Lua only drops
// its handle.
extern "C" int GrNodeGcCmd(lua_State* state) {
  GRLUA_DEBUG_CALL;

  GrNodeUd* data = static_cast<GrNodeUd*>(luaL_checkudata(state, 1, "gr.node"));

  data->node = 0;

  return 0;
}

// The gr table: everything a scene calls as gr.<name>.
static const luaL_Reg kGrlibFunctions[] = {
    {"node", GrNodeCmd},
    {"sphere", GrSphereCmd},
    {"joint", GrJointCmd},
    {"material", GrMaterialCmd},  // deprecated alias for blinn_phong
    {"lambertian", GrLambertianCmd},
    {"blinn_phong", GrBlinnPhongCmd},
    {"mirror", GrMirrorCmd},
    {"metal", GrMetalCmd},
    {"dielectric", GrDielectricCmd},
    {"isotropic", GrIsotropicCmd},
    {"anisotropic", GrAnisotropicCmd},
    {"checkered", GrCheckeredCmd},
    {"uv_checkered", GrUVCheckeredCmd},
    {"noise", GrNoiseCmd},
    {"image_texture", GrImageTextureCmd},
    {"cube", GrCubeCmd},
    {"nh_sphere", GrNhSphereCmd},
    {"nh_box", GrNhBoxCmd},
    {"box", GrBoxCmd},
    {"quad", GrQuadCmd},
    {"constant_medium", GrConstantMediumCmd},
    {"mesh", GrMeshCmd},
    {"gltf", GrGltfCmd},
    {"gltf_camera", GrGltfCameraCmd},
    {"gltf_lights", GrGltfLightsCmd},
    {"area_light", GrAreaLightCmd},
    {"light", GrLightCmd},
    // The raw positional binding. gr.render itself is defined by the Lua
    // shim below, which accepts a named-parameter table and forwards here.
    {"_render", GrRenderCmd},
    // Samples, bounce cap and lens are fields of the gr.render table, not
    // global setters: they describe one render, and a scene that renders
    // more than once wants to vary them per call.
    {"set_snapshot_interval", GrSetSnapshotIntervalCmd},
    {"set_background", GrSetBackgroundCmd},
    {"set_tonemap", GrSetTonemapCmd},
    {0, 0}};

// Methods on a gr.node userdata, reached as node:<name>(). Materials and
// lights are inert handles and need none.
//
// Every node type shares one Lua type rather than mirroring the C++
// hierarchy, so a method that needs a specific subclass downcasts and
// reports the mismatch itself.
static const luaL_Reg kGrlibNodeMethods[] = {
    {"__gc", GrNodeGcCmd},
    {"add_child", GrNodeAddChildCmd},
    {"set_material", GrNodeSetMaterialCmd},
    {"set_emission", GrNodeSetEmissionCmd},
    {"set_sampled", GrNodeSetSampledCmd},
    {"scale", GrNodeScaleCmd},
    {"rotate", GrNodeRotateCmd},
    {"translate", GrNodeTranslateCmd},
    {"render", GrRenderCmd},
    {0, 0}};

// Lua-side prelude, run after the gr table is registered and before the
// scene file is loaded.
//
// Wraps gr.render so a scene passes a named table, not ten positional
// arguments: a row of unlabelled numbers and tuples is unreadable and easy
// to transpose. A positional call is rejected with a message saying so,
// since that form cannot carry an optional field.
//
// Embedded as a string rather than shipped as a .lua file so there is no
// extra path to resolve at runtime.
static const char* gr_prelude = R"PRELUDE(
local _render = gr._render

local known = {
  root = true, output = true, width = true, height = true,
  eye = true, view = true, up = true, fov = true,
  ambient = true, lights = true,
  -- Optional. Absent means "leave whatever is already set".
  samples = true, max_depth = true,
  defocus_angle = true, focus_dist = true, lens_samples = true,
  aperture = true,
}

local order = {
  "root", "output", "width", "height",
  "eye", "view", "up", "fov", "ambient", "lights",
}

-- Appended after the required ten, in this order, always all five. -1 is
-- the "not asked for" sentinel: table.unpack stops at the first nil, so an
-- omitted field cannot simply be left out of the list.
local optional = {
  "samples", "max_depth", "defocus_angle", "focus_dist", "lens_samples",
}

function gr.render(a, ...)
  if type(a) ~= "table" then
    error("gr.render: pass a single table of named fields. The positional "
          .. "form gr.render(root, output, w, h, ...) is gone -- it could "
          .. "not carry an optional field", 2)
  end

  if select("#", ...) > 0 then
    error("gr.render: pass a single table of named fields, and nothing "
          .. "after it", 2)
  end

  -- Catch typos loudly. Without this, `outut = ...` would silently surface
  -- as "missing output" and send you looking in the wrong place.
  for k in pairs(a) do
    if not known[k] then
      error("gr.render: unknown field '" .. tostring(k) .. "'", 2)
    end
  end

  -- A defocus angle with nothing to focus on is a blur with no subject, so
  -- the two are required together rather than one defaulting under the
  -- other. Lens samples do have a sensible default.
  if a.defocus_angle and not a.focus_dist then
    error("gr.render: defocus_angle needs focus_dist -- the lens radius is "
          .. "focus_dist * tan(defocus_angle / 2)", 2)
  end
  if a.focus_dist and not a.defocus_angle then
    error("gr.render: focus_dist needs defocus_angle, or nothing is out of "
          .. "focus and the focus distance has no effect", 2)
  end
  if a.aperture and not a.defocus_angle then
    error("gr.render: aperture needs defocus_angle -- a pinhole is a point "
          .. "and has no opening to shape", 2)
  end

  local args = {}
  for i, name in ipairs(order) do
    local v = a[name]
    if v == nil then
      error("gr.render: missing '" .. name .. "'", 2)
    end
    args[i] = v
  end

  for i, name in ipairs(optional) do
    args[#order + i] = a[name] or -1
  end
  if a.defocus_angle and not a.lens_samples then
    args[#order + 5] = 16
  end

  -- A string, so it cannot share the -1 sentinel. The default is the
  -- physical one: a round opening, which is what a lens has.
  args[#order + #optional + 1] = a.aperture or "disk"

  return _render(table.unpack(args, 1, #order + #optional + 1))
end
)PRELUDE";

// Stand up an interpreter, register gr, run the scene file. Rendering happens
// as a side effect of the scene calling gr.render.
bool RunLua(const std::string& filename) {
  GRLUA_DEBUG("Importing scene from " << filename);

  // Start a lua interpreter
  lua_State* state = luaL_newstate();

  GRLUA_DEBUG("Loading base libraries");

  // Load some base library
  luaL_openlibs(state);

  GRLUA_DEBUG("Setting up our functions");

  // Set up the metatable for gr.node
  luaL_newmetatable(state, "gr.node");
  lua_pushstring(state, "__index");
  lua_pushvalue(state, -2);
  lua_settable(state, -3);

  // Load the gr.node methods
  luaL_setfuncs(state, kGrlibNodeMethods, 0);

  // Load the gr functions
  luaL_setfuncs(state, kGrlibFunctions, 0);
  lua_setglobal(state, "gr");

  GRLUA_DEBUG("Installing the Lua prelude");
  if (luaL_dostring(state, gr_prelude)) {
    LOG_ERROR(kLua) << "gr prelude: " << lua_tostring(state, -1);
    lua_close(state);
    return false;
  }

  GRLUA_DEBUG("Parsing the scene...");
  // Now parse the actual scene
  if (luaL_loadfile(state, filename.c_str()) || lua_pcall(state, 0, 0, 0)) {
    LOG_ERROR(kLua) << filename << ": " << lua_tostring(state, -1);
    return false;
  }
  GRLUA_DEBUG("Closing the interpreter");

  // Close the interpreter, free up any resources not needed
  lua_close(state);

  return true;
}
