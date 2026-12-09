// Termm--Fall 2020

#ifndef RAYTRACER_SRC_SCENE_LIGHT_H_
#define RAYTRACER_SRC_SCENE_LIGHT_H_

#include <glm/glm.hpp>
#include <iosfwd>

class Rng;

// A light with no geometry: a path can never hit one, so its light reaches a
// surface only through the shadow rays aimed at it.
struct Light {
  enum class Type {
    kPoint,        // all directions from `position`
    kSpot,         // a point light masked to a cone around `direction`
    kDirectional,  // parallel rays along `direction`, from infinitely far
    kArea,         // the parallelogram `position` + s*edge_u + t*edge_v
  };

  Light();

  Type type;
  // Point and spot: intensity, divided by the falloff. Directional:
  // irradiance on a surface facing it. Area: radiance leaving its front.
  glm::vec3 colour;
  // Point and spot: where it is. Area: one corner.
  glm::vec3 position;
  // Spot and directional: unit, the way the light travels.
  glm::vec3 direction;
  // Area: the two sides from `position`. It emits only toward
  // cross(edge_u, edge_v), and nothing from its back.
  glm::vec3 edge_u;
  glm::vec3 edge_v;
  // Spot: full strength inside the inner cone, none outside the outer one.
  float cos_inner;
  float cos_outer;
  double falloff[3];
};

// One shadow ray's worth of a light, seen from a shaded point.
struct LightSample {
  // False when the light cannot reach the point at all: outside a spot's
  // cone, or behind an area light. No shadow ray is needed then.
  bool reaches;
  // From the point toward the light. Not unit length for point, spot and
  // area lights: the light sits at t = 1, so geometry beyond it is not an
  // occluder. Unit for a directional light, which nothing lies beyond.
  glm::vec3 to_light;
  float t_max;
  // The light arriving is colour / divisor, before the surface's cosine.
  // Kept as a pair so a point light's arithmetic is the same division by
  // its falloff that it always was, bit for bit.
  glm::vec3 colour;
  float divisor;
};

// Draws from `rng` for area lights only, so a scene without them keeps the
// same random stream.
LightSample SampleLight(const Light& light, const glm::vec3& from, Rng& rng);

// The divisor c0 + c1*d + c2*d^2 from the light's falloff; divide the light's
// colour by it to get the light arriving at distance d.
float Attenuation(const Light& light, float distance);

std::ostream& operator<<(std::ostream& out, const Light& l);

#endif  // RAYTRACER_SRC_SCENE_LIGHT_H_
