// What a mesh hands back at a hit, tested without a render.
//
// The first claim: a ray that hits a mesh comes back with the (u, v) its face's
// vt corners interpolate to, by the BVH and by the linear scan alike.
//
// The mesh is a unit square in z = 0, as two triangles fanned from one quad,
// with vt corners that map it affinely onto [0.1, 0.9] x [0.2, 0.8]. An
// affine map is exactly what barycentric interpolation reproduces, so every
// point on the square has a known (u, v): u = 0.1 + 0.8x, v = 0.2 + 0.6y,
// whichever of the two triangles it lands in.
//
// The points avoid beta == gamma: at (0.25, 0.5), for one, they are equal,
// and a UVAt with the two weights swapped passed there.
//
// The second: a mesh given vertex normals reports their interpolation, on the
// side the ray came from unless told to keep them pointing outward, and the
// face's own normal where they are missing or tip away from the ray.

#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <glm/glm.hpp>
#include <string>
#include <utility>
#include <vector>

#include "core/hit_record.h"
#include "core/ray.h"
#include "geometry/mesh.h"

namespace {

// Writes `body` to an OBJ under tests/out/ and returns its path.
std::string WriteObj(const std::string& name, const std::string& body) {
  std::filesystem::create_directories("tests/out");
  const std::string path = "tests/out/" + name + ".obj";
  std::ofstream(path) << body;
  return path;
}

// The square, with its four vt lines and one quad face written `corners`.
std::string Square(const std::string& corners) {
  return "v 0 0 0\nv 1 0 0\nv 0 1 0\nv 1 1 0\n"
         "vt 0.1 0.2\nvt 0.9 0.2\nvt 0.1 0.8\nvt 0.9 0.8\n"
         "vn 0 0 1\n"
         "f " +
         corners + "\n";
}

// Straight down onto the square at (x, y).
Ray DownAt(float x, float y) {
  return Ray(glm::vec3(x, y, 1.0f), glm::vec3(0.0f, 0.0f, -1.0f), 0.0f,
             nullptr);
}

// Both of the mesh's hit paths at (x, y): IsHit, which takes the BVH when
// one is built, and LinearScan, which never does.
void CheckUV(Mesh& mesh, float x, float y, float u, float v) {
  CAPTURE(x);
  CAPTURE(y);
  for (int path = 0; path < 2; ++path) {
    CAPTURE(path);
    Ray ray = DownAt(x, y);
    HitRecord hit;
    const bool is_hit = path == 0 ? mesh.IsHit(ray, 1e-4f, 10.0f, hit)
                                  : mesh.LinearScan(ray, 1e-4f, 10.0f, hit);
    REQUIRE(is_hit);
    CHECK(hit.GetU() == doctest::Approx(u).epsilon(1e-5));
    CHECK(hit.GetV() == doctest::Approx(v).epsilon(1e-5));
  }
}

// The normal hit from z = `from_z` at (0.25, 0.5) on one triangle in z = 0,
// wound to face +z, whose corners (0,0), (1,0), (0,1) have these normals. The
// weights there are 0.25, 0.25 and 0.5.
glm::vec3 NormalFrom(float from_z, std::vector<glm::vec3> normals,
                     bool keep_outward, glm::vec3 direction = glm::vec3(0.0f)) {
  Mesh mesh({{0, 0, 0}, {1, 0, 0}, {0, 1, 0}}, {Triangle(0, 1, 2)},
            std::move(normals), std::vector<glm::vec2>(3), keep_outward);
  if (direction == glm::vec3(0.0f)) direction = glm::vec3(0, 0, -from_z);
  Ray ray(glm::vec3(0.25f, 0.5f, 0.0f) - direction, direction, 0.0f, nullptr);
  HitRecord hit;
  REQUIRE(mesh.IsHit(ray, 1e-4f, 10.0f, hit));
  return glm::normalize(hit.GetNormal());
}

void CheckNormal(const glm::vec3& got, const glm::vec3& want) {
  CHECK(glm::length(got - glm::normalize(want)) < 1e-5f);
}

}  // namespace

TEST_SUITE("mesh/normal") {
  const std::vector<glm::vec3> kTilted = {{0, 0, 1}, {1, 0, 0}, {0, 1, 0}};
  const glm::vec3 kMixed(0.25f, 0.5f, 0.25f);

  TEST_CASE("mesh normal: vertex normals interpolate and face the ray") {
    CheckNormal(NormalFrom(1.0f, kTilted, false), kMixed);
    CheckNormal(NormalFrom(-1.0f, kTilted, false), -kMixed);
  }

  TEST_CASE("mesh normal: kept outward, the back still reports the front's") {
    CheckNormal(NormalFrom(-1.0f, kTilted, true), kMixed);
  }

  TEST_CASE("mesh normal: the face's own normal stands in for a bad one") {
    const glm::vec3 up(0, 0, 1);
    CheckNormal(NormalFrom(1.0f, std::vector<glm::vec3>(3), false), up);
    // Skimming along +x, the tilted normal points away from the viewer.
    CheckNormal(NormalFrom(1.0f, kTilted, false, glm::vec3(1, 0, -0.1f)), up);
  }
}

TEST_SUITE("mesh/uv") {
  TEST_CASE("mesh uv: v/vt corners interpolate across both fanned triangles") {
    Mesh mesh(WriteObj("uv_square", Square("1/1 2/2 4/4 3/3")));
    REQUIRE(mesh.Faces().size() == 2);
    CheckUV(mesh, 0.20f, 0.70f, 0.1f + 0.8f * 0.20f, 0.2f + 0.6f * 0.70f);
    CheckUV(mesh, 0.70f, 0.20f, 0.1f + 0.8f * 0.70f, 0.2f + 0.6f * 0.20f);
  }
}
