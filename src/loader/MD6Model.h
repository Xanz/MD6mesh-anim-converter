#pragma once
#include "../components/ImportedModel.h"
#include "../util/FileParser.h"
#include "../components/ImportedAnimation.h"

class MD6Model {
public:
  static ImportedModel Load(const char *fileName);

  static ImportedAnimation LoadAnim(const char *fileName);

private:
  static ImportedMesh LoadMesh(Node node);
  static std::array<i32, 3> ParseMeshTri(std::string line);
  static void ParseMeshVert(std::string line, std::vector<ImportedVert> &verts,
                            std::vector<ImportedWeight> &weights,
                            i32 &weightCounter);
  static i32 ParseMeshTrisNum(std::string content);
  static i32 ParseMeshVertNum(std::string content);
  static void LoadJoints(Node node, std::vector<ImportedJoint> &joints);
  static ImportedJoint LoadJoint(const std::string &content);

  static glm::vec3 ComputeWeightPos(const glm::vec3 &vertexPos,
                                    const glm::mat4 &jointWorldMatrix);

  static std::vector<glm::mat4>
  BuildWorldMatrices(const std::vector<ImportedJoint> &joints) {
    std::vector<glm::mat4> world(joints.size());
    for (int i = 0; i < joints.size(); ++i) {
      glm::mat4 T = glm::translate(glm::mat4(1.0f), joints[i].pos);
      glm::mat4 R = glm::mat4_cast(joints[i].orient);
      glm::mat4 S = glm::scale(glm::mat4(1.0f), glm::vec3(1.0f, 1.0f, 1.0f));
      glm::mat4 local = T * R * S;
      if (joints[i].parentIndex >= 0)
        world[i] = world[joints[i].parentIndex] * local;
      else
        world[i] = local;
    }
    return world;
  }
};
