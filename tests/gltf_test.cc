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
//
// A second claim: a camera's eye, view and up come back in world space, its
// field of view in degrees, and only a perspective camera is accepted.
//
// A third: a material becomes the right kind with its colour and emission, and
// a point, directional or spot light comes back in world space, pointing down
// its node's -Z.

#include <doctest/doctest.h>

#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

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

// A .gltf under tests/out/ whose one camera, `camera_json`, sits on a child
// node: translated by (0, 0, 5) and scaled by 2, under a parent turned 90
// degrees about +Y and translated by (10, 0, 0). The turn takes local +Z to
// +X, so the eye lands at (15, 0, 0) and -Z, the view, points down -X.
std::string WriteCameraGltf(const std::string& name,
                            const std::string& camera_json) {
  std::filesystem::create_directories("tests/out");
  const std::string path = "tests/out/" + name + ".gltf";
  std::ofstream(path)
      << R"({"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],)"
      << R"("nodes":[{"translation":[10,0,0],)"
      << R"("rotation":[0,0.70710678,0,0.70710678],"children":[1]},)"
      << R"({"camera":0,"scale":[2,2,2],"translation":[0,0,5]}],)"
      << R"("cameras":[)" << camera_json << "]}";
  return path;
}

void CheckVec(const glm::vec3& got, const glm::vec3& want) {
  CHECK(got.x == doctest::Approx(want.x).epsilon(1e-6));
  CHECK(got.y == doctest::Approx(want.y).epsilon(1e-6));
  CHECK(got.z == doctest::Approx(want.z).epsilon(1e-6));
}

void CheckWorldTriangle(const std::vector<GltfTriangles>& parts) {
  REQUIRE(parts.size() == 1);
  const GltfTriangles& tris = parts[0];
  REQUIRE(tris.vertices.size() == 3);
  REQUIRE(tris.faces.size() == 1);
  const Triangle& f = tris.faces[0];
  CHECK(tris.vertices[f.v1] == glm::vec3(10, 0, 5));
  CHECK(tris.vertices[f.v2] == glm::vec3(12, 0, 5));
  CHECK(tris.vertices[f.v3] == glm::vec3(10, 2, 5));
}

// The one part of WriteGltf's triangle, wearing `material_json`.
GltfTriangles LoadWithMaterial(const std::string& name,
                               const std::string& material_json) {
  const std::string path = WriteGltf(name, 4, true);
  std::ifstream in(path);
  std::string json((std::istreambuf_iterator<char>(in)), {});
  in.close();
  const std::string prim = R"("mode":4)";
  json.replace(json.find(prim), prim.size(), prim + R"(,"material":0)");
  json.insert(json.rfind('}'), R"(,"materials":[)" + material_json + "]");
  std::ofstream(path) << json;

  std::vector<GltfTriangles> parts;
  std::string error;
  REQUIRE_MESSAGE(LoadGltfTriangles(path, &parts, &error), error);
  REQUIRE(parts.size() == 1);
  return parts[0];
}

template <typename Kind>
bool Is(const GltfTriangles& part) {
  return dynamic_cast<Kind*>(part.material) != nullptr;
}

}  // namespace

TEST_SUITE("geometry/gltf") {
  TEST_CASE("gltf: each material becomes the stated kind") {
    CHECK(Is<LambertianMaterial>(LoadWithMaterial(
        "matte", R"({"pbrMetallicRoughness":{"metallicFactor":0}})")));
    CHECK(Is<MetalMaterial>(LoadWithMaterial(
        "metal", R"({"pbrMetallicRoughness":{"metallicFactor":1}})")));
    // Transmission wins over metallic, whose default is 1.
    CHECK(Is<DielectricMaterial>(LoadWithMaterial(
        "glass", R"({"extensions":{"KHR_materials_transmission":)"
                 R"({"transmissionFactor":1}}})")));
  }

  TEST_CASE("gltf: base colour and emission come through") {
    const GltfTriangles part = LoadWithMaterial(
        "lamp",
        R"({"pbrMetallicRoughness":{"metallicFactor":0,)"
        R"("baseColorFactor":[0.5,0.25,0.125,1]},)"
        R"("emissiveFactor":[1,0.5,0],"extensions":)"
        R"({"KHR_materials_emissive_strength":{"emissiveStrength":4}}})");
    CheckVec(part.material->Albedo(HitRecord()), glm::vec3(0.5, 0.25, 0.125));
    CheckVec(part.emission, glm::vec3(4, 2, 0));
  }

  TEST_CASE("gltf: point, sun and spot lights come back in world space") {
    // The spot is turned -90 degrees about X, as an exporter turns a light
    // that points down in a Z-up tool: its local -Z must come out as -Y.
    std::filesystem::create_directories("tests/out");
    std::ofstream("tests/out/lights.gltf")
        << R"({"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],)"
        << R"("nodes":[{"translation":[10,0,0],"children":[1,2,3]},)"
        << R"({"translation":[0,0,5],"extensions":)"
        << R"({"KHR_lights_punctual":{"light":0}}},)"
        << R"({"extensions":{"KHR_lights_punctual":{"light":1}}},)"
        << R"({"rotation":[-0.70710678,0,0,0.70710678],"extensions":)"
        << R"({"KHR_lights_punctual":{"light":2}}}],)"
        << R"("extensions":{"KHR_lights_punctual":{"lights":[)"
        << R"({"type":"point","color":[1,0.5,0],"intensity":8},)"
        << R"({"type":"directional","intensity":3},)"
        << R"({"type":"spot","spot":{"innerConeAngle":0.25,)"
        << R"("outerConeAngle":0.5}}]}}})";
    std::vector<Light> lights;
    std::string error;
    REQUIRE_MESSAGE(LoadGltfLights("tests/out/lights.gltf", &lights, &error),
                    error);
    REQUIRE(lights.size() == 3);

    CHECK(lights[0].type == Light::Type::kPoint);
    CheckVec(lights[0].position, glm::vec3(10, 0, 5));
    CheckVec(lights[0].colour, glm::vec3(8, 4, 0));
    CHECK(Attenuation(lights[0], 3.0f) == 9.0f);

    CHECK(lights[1].type == Light::Type::kDirectional);
    CheckVec(lights[1].direction, glm::vec3(0, 0, -1));
    CheckVec(lights[1].colour, glm::vec3(3, 3, 3));

    CHECK(lights[2].type == Light::Type::kSpot);
    CheckVec(lights[2].position, glm::vec3(10, 0, 0));
    CheckVec(lights[2].direction, glm::vec3(0, -1, 0));
    CHECK(lights[2].cos_inner == doctest::Approx(std::cos(0.25f)));
    CHECK(lights[2].cos_outer == doctest::Approx(std::cos(0.5f)));
    CHECK(Attenuation(lights[2], 3.0f) == 9.0f);
  }

  TEST_CASE("gltf: an indexed triangle comes back in world space") {
    std::vector<GltfTriangles> tris;
    std::string error;
    REQUIRE_MESSAGE(
        LoadGltfTriangles(WriteGltf("indexed", 4, true), &tris, &error), error);
    CheckWorldTriangle(tris);
  }

  TEST_CASE("gltf: without indices, vertices in order make the triangle") {
    std::vector<GltfTriangles> tris;
    std::string error;
    REQUIRE_MESSAGE(
        LoadGltfTriangles(WriteGltf("unindexed", 4, false), &tris, &error),
        error);
    CheckWorldTriangle(tris);
  }

  TEST_CASE("gltf: a primitive that is not triangles is refused by name") {
    std::vector<GltfTriangles> tris;
    std::string error;
    CHECK_FALSE(LoadGltfTriangles(WriteGltf("strip", 5, true), &tris, &error));
    CHECK(error.find("triangle_strip") != std::string::npos);
  }

  TEST_CASE("gltf: a missing file fails with its path") {
    std::vector<GltfTriangles> tris;
    std::string error;
    CHECK_FALSE(LoadGltfTriangles("tests/out/no_such.glb", &tris, &error));
    CHECK(error.find("no_such.glb") != std::string::npos);
  }

  TEST_CASE("gltf: a camera comes back in world space, its axes unit length") {
    GltfCamera camera;
    std::string error;
    const std::string path = WriteCameraGltf(
        "camera", R"({"type":"perspective","perspective":{"yfov":0.5,)"
                  R"("znear":0.1}})");
    REQUIRE_MESSAGE(LoadGltfCamera(path, &camera, &error), error);
    CheckVec(camera.eye, glm::vec3(15, 0, 0));
    CheckVec(camera.view, glm::vec3(-1, 0, 0));
    CheckVec(camera.up, glm::vec3(0, 1, 0));
    CHECK(camera.fovy_degrees ==
          doctest::Approx(0.5 * 180.0 / 3.14159265358979));
  }

  TEST_CASE("gltf: an orthographic camera is refused") {
    GltfCamera camera;
    std::string error;
    const std::string path = WriteCameraGltf(
        "ortho", R"({"name":"flat","type":"orthographic","orthographic":)"
                 R"({"xmag":1,"ymag":1,"zfar":10,"znear":0.1}})");
    CHECK_FALSE(LoadGltfCamera(path, &camera, &error));
    CHECK(error.find("flat is not perspective") != std::string::npos);
  }

  TEST_CASE("gltf: a file without a camera fails by saying so") {
    GltfCamera camera;
    std::string error;
    CHECK_FALSE(
        LoadGltfCamera(WriteGltf("no_camera", 4, true), &camera, &error));
    CHECK(error.find("has no camera") != std::string::npos);
  }
}  // TEST_SUITE geometry/gltf
