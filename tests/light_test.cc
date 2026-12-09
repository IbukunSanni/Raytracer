// A point light's falloff divisor, c0 + c1*d + c2*d^2, checked at distances
// where every value is a small whole number a float holds exactly.
//
// Three claims. Inverse-square falloff (0, 0, 1) quarters the light when the
// distance doubles. The default (1, 0, 0) divides by exactly 1 at every
// distance, so a scene that never asks for falloff renders bit for bit as it
// did before falloff existed. And all three terms add: (1, 1, 1) at d = 2 is
// 1 + 2 + 4.
//
// The checks use ==, not Approx: "exactly 1" is the claim, and a tolerance
// would pass a default that is merely close to it.
//
// Then one shadow ray's worth of each kind of light. A spot is the point
// light inside its inner cone, fades between the cones and is gone outside
// the outer one. A directional light reaches from infinitely far with no
// falloff. An area light lights only its front, and seen from far away it
// is a point light whose intensity is its radiance times its area. Only an
// area light draws random numbers.

#include <doctest/doctest.h>

#include <cmath>
#include <initializer_list>
#include <limits>

#include "render/sampling.h"
#include "scene/light.h"

namespace {

Light MakeLight(double c0, double c1, double c2) {
  Light light;
  light.falloff[0] = c0;
  light.falloff[1] = c1;
  light.falloff[2] = c2;
  return light;
}

}  // namespace

TEST_SUITE("scene/light") {
  TEST_CASE(
      "light: inverse-square falloff quarters the light at twice the "
      "distance") {
    const Light light = MakeLight(0.0, 0.0, 1.0);
    CHECK(Attenuation(light, 1.0f) == 1.0f);
    CHECK(Attenuation(light, 2.0f) == 4.0f);
  }

  TEST_CASE("light: the default falloff divides by exactly 1 at any distance") {
    const Light light;
    for (float d : {0.001f, 0.5f, 1.0f, 7.3f, 1000.0f}) {
      CAPTURE(d);
      CHECK(Attenuation(light, d) == 1.0f);
    }
  }

  TEST_CASE("light: a falloff of all ones at distance 2 is 1 + 2 + 4") {
    const Light light = MakeLight(1.0, 1.0, 1.0);
    CHECK(Attenuation(light, 2.0f) == 7.0f);
  }

  TEST_CASE("light: a point light draws no random numbers") {
    Light light = MakeLight(0.0, 0.0, 1.0);
    light.position = glm::vec3(0, 2, 0);
    Rng used(7);
    Rng untouched(7);
    const LightSample s = SampleLight(light, glm::vec3(0), used);
    CHECK(s.reaches);
    CHECK(s.t_max == 1.0f);
    CHECK(s.divisor == 4.0f);
    CHECK(used.Next() == untouched.Next());
  }

  TEST_CASE(
      "light: a spot is full inside its inner cone, gone past its outer") {
    Light light = MakeLight(0.0, 0.0, 1.0);
    light.type = Light::Type::kSpot;
    light.colour = glm::vec3(1.0f);
    light.position = glm::vec3(0, 1, 0);
    light.direction = glm::vec3(0, -1, 0);
    light.cos_inner = std::cos(0.2f);
    light.cos_outer = std::cos(0.6f);
    Rng rng(1);

    const LightSample below = SampleLight(light, glm::vec3(0, 0, 0), rng);
    CHECK(below.reaches);
    CHECK(below.colour.x == 1.0f);

    // tan(0.4) from straight down: between the cones.
    const LightSample edge =
        SampleLight(light, glm::vec3(std::tan(0.4f), 0, 0), rng);
    CHECK(edge.reaches);
    CHECK(edge.colour.x > 0.0f);
    CHECK(edge.colour.x < 1.0f);

    const LightSample outside = SampleLight(light, glm::vec3(5, 0, 0), rng);
    CHECK_FALSE(outside.reaches);
  }

  TEST_CASE("light: a directional light reaches from infinitely far") {
    Light light;
    light.type = Light::Type::kDirectional;
    light.colour = glm::vec3(3.0f);
    light.direction = glm::vec3(0, -1, 0);
    Rng rng(1);
    const LightSample s = SampleLight(light, glm::vec3(1000, 5, -7), rng);
    CHECK(s.reaches);
    CHECK(s.to_light == glm::vec3(0, 1, 0));
    CHECK(s.t_max == std::numeric_limits<float>::max());
    CHECK(s.colour / s.divisor == glm::vec3(3.0f));
  }

  TEST_CASE("light: a small area light far away is a point light of L * area") {
    // A 0.01 x 0.01 square 10 above the origin, facing down.
    Light light;
    light.type = Light::Type::kArea;
    light.colour = glm::vec3(2.0f);
    light.position = glm::vec3(-0.005f, 10.0f, -0.005f);
    light.edge_u = glm::vec3(0.01f, 0, 0);
    light.edge_v = glm::vec3(0, 0, 0.01f);  // cross(u, v) points down
    Rng rng(3);
    const float point_like = 2.0f * 1e-4f / 100.0f;
    for (int k = 0; k < 8; ++k) {
      const LightSample s = SampleLight(light, glm::vec3(0), rng);
      REQUIRE(s.reaches);
      CHECK(s.t_max == 1.0f);
      CHECK(s.colour.x / s.divisor ==
            doctest::Approx(point_like).epsilon(1e-3));
    }

    // From above, the point sees its back.
    const LightSample behind = SampleLight(light, glm::vec3(0, 20, 0), rng);
    CHECK_FALSE(behind.reaches);
  }
}  // TEST_SUITE scene/light
