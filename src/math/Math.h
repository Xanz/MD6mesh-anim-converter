/*
 * Generic math functions
 */
#pragma once
#include "../util/Types.h"
#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"

/*
 * Handles cases where vector can be zero.
 */
static inline glm::vec3 SafeNormalize(glm::vec3 vector) {
  if (vector.x == 0.0f && vector.y == 0.0f && vector.z == 0.0f) {
    return glm::vec3(0.0f);
  } else if (vector.length() > 0.0f) {
    return glm::normalize(vector);
  }
}

/*
 * Convert degrees to radians
 */
f32 math_to_radians(f32 degrees);
