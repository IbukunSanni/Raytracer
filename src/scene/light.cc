// Termm--Fall 2020

#include "scene/light.h"

#include <algorithm>
#include <glm/ext.hpp>
#include <iostream>
#include <limits>

#include "render/sampling.h"

Light::Light()
    : type(Type::kPoint),
      colour(0.0, 0.0, 0.0),
      position(0.0, 0.0, 0.0),
      direction(0.0, 0.0, -1.0),
      edge_u(0.0f),
      edge_v(0.0f),
      cos_inner(-1.0f),
      cos_outer(-1.0f) {
  falloff[0] = 1.0;
  falloff[1] = 0.0;
  falloff[2] = 0.0;
}

// The glTF spot falloff: linear in the cosine between the two cones, then
// squared, so the edge fades smoothly instead of ending in a hard ring.
static float SpotFactor(const Light& light, const glm::vec3& light_to_point) {
  const float cos_angle = glm::dot(light.direction, light_to_point);
  const float scale =
      1.0f / std::max(0.001f, light.cos_inner - light.cos_outer);
  const float t = std::clamp((cos_angle - light.cos_outer) * scale, 0.0f, 1.0f);
  return t * t;
}

LightSample SampleLight(const Light& light, const glm::vec3& from, Rng& rng) {
  LightSample s;
  s.reaches = true;
  s.t_max = 1.0f;
  s.colour = light.colour;
  switch (light.type) {
    case Light::Type::kPoint:
      s.to_light = light.position - from;
      s.divisor = Attenuation(light, glm::length(s.to_light));
      break;
    case Light::Type::kSpot: {
      s.to_light = light.position - from;
      const float d = glm::length(s.to_light);
      const float factor = SpotFactor(light, -s.to_light / d);
      s.reaches = factor > 0.0f;
      s.colour *= factor;
      s.divisor = Attenuation(light, d);
      break;
    }
    case Light::Type::kDirectional:
      s.to_light = -light.direction;
      s.t_max = std::numeric_limits<float>::max();
      s.divisor = 1.0f;
      break;
    case Light::Type::kArea: {
      // Uniform over the area, density 1/area. Converted to the solid angle
      // the shaded point sees, that is cos_light * area / d^2.
      const float a = rng.Next();
      const float b = rng.Next();
      s.to_light = light.position + a * light.edge_u + b * light.edge_v - from;
      const glm::vec3 normal = glm::cross(light.edge_u, light.edge_v);
      const float area = glm::length(normal);
      const float d2 = glm::dot(s.to_light, s.to_light);
      const float cos_light =
          glm::dot(normal, -s.to_light) / (area * std::sqrt(d2));
      s.reaches = cos_light > 0.0f;
      s.colour *= cos_light * area;
      s.divisor = d2;
      break;
    }
  }
  return s;
}

float Attenuation(const Light& light, float distance) {
  const auto& [c0, c1, c2] = light.falloff;
  const double d = distance;
  return static_cast<float>(c0 + c1 * d + c2 * d * d);
}

static const char* TypeName(Light::Type type) {
  switch (type) {
    case Light::Type::kPoint:
      return "point";
    case Light::Type::kSpot:
      return "spot";
    case Light::Type::kDirectional:
      return "directional";
    case Light::Type::kArea:
      return "area";
  }
  return "?";
}

std::ostream& operator<<(std::ostream& out, const Light& l) {
  out << "L[" << TypeName(l.type) << ", " << glm::to_string(l.colour) << ", ";
  switch (l.type) {
    case Light::Type::kSpot:
      out << glm::to_string(l.position) << ", " << glm::to_string(l.direction)
          << ", cos " << l.cos_inner << "/" << l.cos_outer << ", ";
      break;
    case Light::Type::kDirectional:
      out << glm::to_string(l.direction) << ", ";
      break;
    case Light::Type::kArea:
      out << glm::to_string(l.position) << ", " << glm::to_string(l.edge_u)
          << ", " << glm::to_string(l.edge_v) << ", ";
      break;
    case Light::Type::kPoint:
      out << glm::to_string(l.position) << ", ";
      break;
  }
  for (int i = 0; i < 3; i++) {
    if (i > 0) out << ", ";
    out << l.falloff[i];
  }
  out << "]";
  return out;
}
