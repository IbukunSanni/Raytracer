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

#include <doctest/doctest.h>

#include <initializer_list>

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
}  // TEST_SUITE scene/light
