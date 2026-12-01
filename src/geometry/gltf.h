#ifndef RAYTRACER_SRC_GEOMETRY_GLTF_H_
#define RAYTRACER_SRC_GEOMETRY_GLTF_H_

#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "geometry/mesh.h"

// Every triangle in a glTF file's scene, with each node's world transform
// already applied to its vertices, so one flat Mesh can hold them all.
struct GltfTriangles {
  std::vector<glm::vec3> vertices;
  std::vector<Triangle> faces;
};

// Reads a .gltf or .glb into `out`. Walks the default scene (the first one
// when none is marked default) from its roots; a mesh used by two nodes is
// copied twice. A primitive that is not a triangle list fails the load,
// naming its mode. Returns false and fills `error` on any failure.
bool LoadGltfTriangles(const std::string& path, GltfTriangles* out,
                       std::string* error);

#endif  // RAYTRACER_SRC_GEOMETRY_GLTF_H_
