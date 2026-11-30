// Termm--Fall 2020

#include "scene/light.h"

#include <glm/ext.hpp>
#include <iostream>

Light::Light() : colour(0.0, 0.0, 0.0), position(0.0, 0.0, 0.0) {
  falloff[0] = 1.0;
  falloff[1] = 0.0;
  falloff[2] = 0.0;
}

float Attenuation(const Light& light, float distance) {
  const auto& [c0, c1, c2] = light.falloff;
  const double d = distance;
  return static_cast<float>(c0 + c1 * d + c2 * d * d);
}

std::ostream& operator<<(std::ostream& out, const Light& l) {
  out << "L[" << glm::to_string(l.colour) << ", " << glm::to_string(l.position)
      << ", ";
  for (int i = 0; i < 3; i++) {
    if (i > 0) out << ", ";
    out << l.falloff[i];
  }
  out << "]";
  return out;
}
