#ifndef RAYTRACER_SRC_GEOMETRY_GLTF_H_
#define RAYTRACER_SRC_GEOMETRY_GLTF_H_

#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "geometry/mesh.h"
#include "scene/light.h"
#include "scene/material.h"

// Every triangle in a glTF file's scene that shares one material, with each
// node's world transform already applied, so one flat Mesh can hold them all.
struct GltfTriangles {
  std::vector<glm::vec3> vertices;
  std::vector<glm::vec3>
      normals;                 // one per vertex; zero where the file has none
  std::vector<glm::vec2> uvs;  // one per vertex, v running bottom to top
  std::vector<Triangle> faces;
  Material* material = nullptr;
  glm::vec3 emission = glm::vec3(0.0f);  // radiance
};

// Reads a .gltf or .glb into `out`, one entry per material in use. Walks the
// default scene (the first one when none is marked default) from its roots; a
// mesh used by two nodes is copied twice. A primitive that is not a triangle
// list fails the load, naming its mode. Returns false and fills `error` on
// any failure.
//
// glTF's metallic-roughness material becomes one of this renderer's:
//   - transmission above 0.5: dielectric, with the file's index of refraction;
//   - otherwise metallic above 0.5: metal, its fuzz the roughness;
//   - otherwise: Lambertian.
// Lost on the way: roughness and highlights on non-metals, the brighter rim of
// metals, the tint of glass, sheen, and every texture but the base colour's. A
// surface whose metalness is in a texture comes out Lambertian.
bool LoadGltfTriangles(const std::string& path, std::vector<GltfTriangles>* out,
                       std::string* error);

// Reads the point, spot and directional lights of the same scene. A point or
// spot intensity is taken as watts per steradian and a directional one as
// watts per square metre, so a Blender export needs its Lighting Mode set to
// Unitless. glTF has no area lights; they never reach the file.
bool LoadGltfLights(const std::string& path, std::vector<Light>* out,
                    std::string* error);

// A glTF perspective camera in world space, in the terms gr.render takes.
// `view` and `up` are unit length; `fovy_degrees` is the vertical field of
// view, which glTF stores as `yfov` in radians.
struct GltfCamera {
  glm::vec3 eye;
  glm::vec3 view;
  glm::vec3 up;
  double fovy_degrees;
};

// Reads the first camera met walking the default scene depth-first from its
// roots. A camera looks down its node's local -Z with +Y up, so those axes
// and the origin go through the node's world matrix. A file with no camera,
// or whose camera is orthographic, fails. Returns false and fills `error`.
bool LoadGltfCamera(const std::string& path, GltfCamera* out,
                    std::string* error);

#endif  // RAYTRACER_SRC_GEOMETRY_GLTF_H_
