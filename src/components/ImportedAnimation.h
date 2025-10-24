#pragma once
#include <glm/glm.hpp>
#include "../util/Types.h"
#include <vector>
#include <iostream>
#include <glm/gtc/quaternion.hpp>

struct ImportedAnimJoint {
  std::string name;
  int parent;
  int flags;
  int startIndex;
};

struct ImportedAnimFrameJoint {
  glm::vec3 pos;
  glm::quat orient;
};

struct ImportedAnimation {
  std::vector<ImportedAnimFrameJoint> baseFrameJoints;
  std::vector<ImportedAnimJoint> joints;
  std::vector<std::vector<ImportedAnimFrameJoint>> frames;
  i32 frameRate;
};