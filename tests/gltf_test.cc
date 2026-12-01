// The glTF loader, tested without a render.
//
// One claim: every triangle comes back with its node's world transform baked
// into its vertices, and a primitive that is not a triangle list is refused.
//
// The file is written here, its buffer a base64 data URI: one triangle
// (0,0,0), (1,0,0), (0,1,0) with uint16 indices. Its node is the child of a
// node translated by (10, 0, 0); the child itself scales by 2 and translates
// by (0, 0, 5). World = parent * child, so corner (1,0,0) lands at
// (12, 0, 5). Applied in the other order it would land at (22, 0, 5).

#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <string>

#include "geometry/gltf.h"

namespace {

constexpr char kBuffer[] =
    "data:application/octet-stream;base64,"
    "AAAAAAAAAAAAAAAAAACAPwAAAAAAAAAAAAAAAAAAgD8AAAAAAAABAAIAAAA=";

// A .gltf under tests/out/ whose one primitive has `mode` (4 = triangles)
// and, when `indexed`, the index accessor.
std::string WriteGltf(const std::string& name, int mode, bool indexed) {
  std::filesystem::create_directories("tests/out");
  const std::string path = "tests/out/" + name + ".gltf";
  std::ofstream(path)
      << R"({"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],)"
      << R"("nodes":[{"translation":[10,0,0],"children":[1]},)"
      << R"({"mesh":0,"scale":[2,2,2],"translation":[0,0,5]}],)"
      << R"("meshes":[{"name":"tri","primitives":[{"attributes":{"POSITION":0},)"
      << (indexed ? R"("indices":1,)" : "") << R"("mode":)" << mode
      << R"(}]}],)"
      << R"("buffers":[{"byteLength":44,"uri":")" << kBuffer << R"("}],)"
      << R"("bufferViews":[{"buffer":0,"byteLength":36},)"
      << R"({"buffer":0,"byteOffset":36,"byteLength":6}],)"
      << R"("accessors":[{"bufferView":0,"componentType":5126,"count":3,)"
      << R"("type":"VEC3","min":[0,0,0],"max":[1,1,0]},)"
      << R"({"bufferView":1,"componentType":5123,"count":3,"type":"SCALAR"}]})";
  return path;
}

void CheckWorldTriangle(const GltfTriangles& tris) {
  REQUIRE(tris.vertices.size() == 3);
  REQUIRE(tris.faces.size() == 1);
  const Triangle& f = tris.faces[0];
  CHECK(tris.vertices[f.v1] == glm::vec3(10, 0, 5));
  CHECK(tris.vertices[f.v2] == glm::vec3(12, 0, 5));
  CHECK(tris.vertices[f.v3] == glm::vec3(10, 2, 5));
}

}  // namespace

TEST_SUITE("geometry/gltf") {
  TEST_CASE("gltf: an indexed triangle comes back in world space") {
    GltfTriangles tris;
    std::string error;
    REQUIRE_MESSAGE(
        LoadGltfTriangles(WriteGltf("indexed", 4, true), &tris, &error), error);
    CheckWorldTriangle(tris);
  }

  TEST_CASE("gltf: without indices, vertices in order make the triangle") {
    GltfTriangles tris;
    std::string error;
    REQUIRE_MESSAGE(
        LoadGltfTriangles(WriteGltf("unindexed", 4, false), &tris, &error),
        error);
    CheckWorldTriangle(tris);
  }

  TEST_CASE("gltf: a primitive that is not triangles is refused by name") {
    GltfTriangles tris;
    std::string error;
    CHECK_FALSE(LoadGltfTriangles(WriteGltf("strip", 5, true), &tris, &error));
    CHECK(error.find("triangle_strip") != std::string::npos);
  }

  TEST_CASE("gltf: a missing file fails with its path") {
    GltfTriangles tris;
    std::string error;
    CHECK_FALSE(LoadGltfTriangles("tests/out/no_such.glb", &tris, &error));
    CHECK(error.find("no_such.glb") != std::string::npos);
  }
}  // TEST_SUITE geometry/gltf
