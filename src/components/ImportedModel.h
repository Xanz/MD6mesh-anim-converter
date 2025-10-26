#pragma once
#include <glm/glm.hpp>
#include "../util/Types.h"
#include <vector>
#include <iostream>
#include <array>
#include <glm/gtc/quaternion.hpp>

struct ImportedJoint {
  std::string name;
  int parentIndex;
  glm::vec3 pos;
  glm::quat orient; // x,y,z stored, w computed

  ImportedJoint() {
    name = "";
    parentIndex = 0;
    pos = glm::vec3(0.0f, 0.0f, 0.0f);
    orient = glm::quat();
  }
};

struct ImportedVert {
  f32 u, v;
  i32 startWeight;
  i32 countWeight;
};

struct ImportedWeight {
  i32 joint;
  f32 bias;
  glm::vec3 pos;
};

struct ImportedMesh {
  std::vector<ImportedVert> verts;
  std::vector<std::array<i32, 3>> tris;
  std::vector<ImportedWeight> weights;
};

struct ImportedModel {
  std::vector<ImportedMesh> meshes;
  std::vector<ImportedJoint> joints;
};
