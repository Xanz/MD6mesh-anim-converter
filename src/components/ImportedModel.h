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
  int joint;
  float bias;
  glm::vec3 pos;
  float u, v;
  int startWeight;
  int countWeight;
};

struct ImportedMesh {
  std::vector<ImportedVert> verts;
  std::vector<std::array<i32, 3>> tris;
};

struct ImportedModel {
  std::vector<ImportedMesh> meshes;
  std::vector<ImportedJoint> joints;
};
