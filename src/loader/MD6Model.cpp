#include "MD6Model.h"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <array>
#include <filesystem>
#include "../util/MD5Exporter.h"
#include "../util/String.h"

/// Parses the MD6mesh joint.
/// @param content line containing the joint information.
/// @return The parsed joint data.
ImportedJoint MD6Model::LoadJoint(const std::string &content) {
  ImportedJoint joint = ImportedJoint();
  std::istringstream ss(content);
  std::string name;
  std::string skippedChar;
  ss >> name;
  joint.name = name.substr(1, name.size() - 2);
  ss >> joint.parentIndex;
  ss >> skippedChar;
  for (i32 i = 0; i < 10; i++) {
    ss >> skippedChar;
  }
  ss >> joint.orient.x;
  ss >> joint.orient.y;
  ss >> joint.orient.z;
  ss >> joint.orient.w;

  // Skip scale we don't use it.
  for (i32 i = 0; i < 7; i++) {
    ss >> skippedChar;
  }
  ss >> joint.pos.x;
  ss >> joint.pos.y;
  ss >> joint.pos.z;

  return joint;
}

/// Iterates through content and populates the joint vector.
/// @param node Contains the data to parse.
/// @param joints Vector to collect parsed data.
void MD6Model::LoadJoints(Node node, std::vector<ImportedJoint> &joints) {
  for (i32 i = 0; i < node.content.size(); i++) {
    joints.push_back(LoadJoint(node.content[i].c_str()));
  }
}

/// Parses the MD6 header vert number.
/// @param content the line containing the data to parse.
/// @return the parsed vert number.
i32 MD6Model::ParseMeshVertNum(std::string content) {
  std::istringstream ss(content);
  i32 result = 0;
  ss.ignore(5); // verts
  ss >> result;
  return result;
}
/// Parses the MD6 header tris number.
/// @param content the line containing the data to parse.
/// @return the parsed tris number.
i32 MD6Model::ParseMeshTrisNum(std::string content) {
  std::istringstream ss(content);
  i32 result = 0;
  ss.ignore(4); // numtris
  ss >> result;
  return result;
}

/// Parses the md6 mesh vert
/// @param line the line to parse
/// @param verts the vector to collect the parsed verts.
/// @param weightCounter This tracks the weight counter used later for MD5
/// exporting.
void MD6Model::ParseMeshVert(std::string line, std::vector<ImportedVert> &verts,
                             std::vector<ImportedWeight> &weights,
                             i32 &weightCounter) {
  ImportedVert vert;
  i32 index = 0;
  glm::vec3 position;
  std::vector<ImportedWeight> weight;
  weight.resize(4); // We have a maximum number of 4 weights

  std::sscanf(line.c_str(),
              "vert %i ( %f %f %f ) ( %f %f ) ( %i %i %i %i %f %f %f %f )",
              &index, &position.x, &position.y, &position.z, &vert.u, &vert.v,
              &weight[0].joint, &weight[1].joint, &weight[2].joint,
              &weight[3].joint, &weight[0].bias, &weight[1].bias,
              &weight[2].bias, &weight[3].bias);

  i32 numWeights = 0;
  for (i32 i = 0; i < weight.size(); i++) {
    // Skip weights for joint -1
    if (weight[i].joint == -1) {
      continue;
    }

    weights.push_back(weight[i]);
    weights[weightCounter + i].pos = position;
    numWeights++;
  }

  // This is the number of used weights not parsed weights.
  vert.countWeight = numWeights;
  // Set the starting weight.
  vert.startWeight = weightCounter;

  weightCounter += numWeights;

  verts[index] = vert;
}

/// Parses the md6mesh tris.
/// @param line the line to parse
/// @return the parsed tris
std::array<i32, 3> MD6Model::ParseMeshTri(std::string line) {
  std::array<i32, 3> tri;
  i32 index = 0;
  std::sscanf(line.c_str(), "tri %i %i %i %i %*[^]", &index, &tri[0], &tri[1],
              &tri[2]);
  return tri;
}

/// Handles a single mesh and returns the parsed mesh data.
/// @param node content to parse.
/// @return the parsed mesh data.
ImportedMesh MD6Model::LoadMesh(Node node) {
  ImportedMesh mesh = ImportedMesh();
  i32 numVerts = 0;
  i32 numTris = 0;
  // Used to count the number of weights loaded.
  i32 weightCount = 0;

  // Parse the headers
  for (i32 i = 0; i < node.content.size(); i++) {
    std::string line = node.content[i];

    if (String::Find(line, "verts")) {
      numVerts = ParseMeshVertNum(line);
      mesh.verts.resize(numVerts);
    }

    if (String::Find(line, "tris")) {
      numTris = ParseMeshTrisNum(line);
    }
  }

  // Handle verts
  for (i32 i = 0; i < node.children[0].content.size(); i++) {
    std::string line = node.children[0].content[i];

    if (String::Find(line, "vert")) {
      ParseMeshVert(line, mesh.verts, mesh.weights, weightCount);
    }
  }

  // Handle tris
  for (i32 i = 0; i < node.children[1].content.size(); i++) {
    std::string line = node.children[1].content[i];
    if (String::Find(line, "tri")) {
      mesh.tris.push_back(ParseMeshTri(line));
    }
  }

  if (numVerts != mesh.verts.size()) {
    std::cout << "Parsed verts does not match expected vert size" << std::endl;
  }

  if (numTris != mesh.tris.size()) {
    std::cout << "Parsed tris does not match expected tris size" << std::endl;
  }

  return mesh;
}

/// Converts to MD5 style vert positions
/// @param vertexPos The vertex position to transform
/// @param jointWorldMatrix the calculated world matrix.
/// @return calculated vertex position to match MD5 expected format.
glm::vec3 MD6Model::ComputeWeightPos(const glm::vec3 &vertexPos,
                                     const glm::mat4 &jointWorldMatrix) {
  glm::mat4 inv = glm::inverse(jointWorldMatrix);
  glm::vec4 local = inv * glm::vec4(vertexPos, 1.0f);
  return glm::vec3(local);
}

/// Main entry point in MD6 mesh loading.
/// @param fileName The name of the file to load.
/// @return The parsed model data, complete with all mesh data and skeleton
/// information.
ImportedModel MD6Model::Load(const char *fileName) {
  ImportedModel model = ImportedModel();

  FileParser parser = FileParser();
  if (!parser.Open(fileName)) {
    std::cout << "Failed to load model" << std::endl;
    return model;
  }

  i32 numJoints = 0;
  i32 numMeshes = 0;

  parser.ExpectString("numMeshes");
  numMeshes = parser.ReadInt();

  parser.ExpectString("numJoints");
  numJoints = parser.ReadInt();

  parser.ExpectString("joints");
  Node jointsNode = parser.ReadBraceContent();
  LoadJoints(jointsNode, model.joints);

  if (numJoints != model.joints.size()) {
    std::cout << "Number of joints does not match parsed joint count." << std::endl;
  }

  for (i32 i = 0; i < numMeshes; i++) {
    parser.ExpectString("mesh {");
    Node meshNode = parser.ReadBraceContent();
    model.meshes.push_back(LoadMesh(meshNode));
  }

  std::vector<glm::mat4> jointMatrixes = BuildWorldMatrices(model.joints);

  for (i32 i = 0; i < model.meshes.size(); i++) {
    for (i32 j = 0; j < model.meshes[i].weights.size(); j++) {
      model.meshes[i].weights[j].pos =
          ComputeWeightPos(model.meshes[i].weights[j].pos,
                           jointMatrixes[model.meshes[i].weights[j].joint]);
    }
  }

  // Skip root node
  // Iterate through all joints and apply positions relative to parent.
  for (i32 i = 1; i < model.joints.size(); i++) {
    i32 parentIndex = model.joints[i].parentIndex;
    if (parentIndex >= 0) {
      const ImportedJoint &p = model.joints[parentIndex];
      model.joints[i].pos = p.orient * model.joints[i].pos + p.pos;
      model.joints[i].orient =
          glm::normalize(p.orient * model.joints[i].orient);
    }
  }

  parser.Close();

  // We auto export into MD5.
  // Get the filename.
  std::string exportFileName = String::GetFilename(fileName);

  // Replace the old extension.
  std::string exportedFileName =
      String::RemoveFileExtension(exportFileName).append(".md5mesh");

  // Construct new path.
  std::string exportFilePath =
      std::string("exported/").append(exportedFileName);

  MD5Exporter::ExportMesh(model, exportFilePath);
  return model;
}

/// Parse the md6 anim joint.
/// @param line The line to parse.
/// @param joint Joint to populate.
void LoadAnimJoint(std::string line, ImportedAnimJoint &joint) {
  std::istringstream ss(line);
  std::string name;
  std::string skippedChar;
  ss >> name;
  joint.name = name.substr(1, name.size() - 2);
  ss >> joint.parent;
}

/// Loads the joint hierarchy.
/// @param node The node to parse.
/// @param joints Joint vector to populate should be reversed in advance.
void LoadHierarchy(Node node, std::vector<ImportedAnimJoint> &joints) {
  for (i32 i = 0; i < node.content.size(); i++) {
    LoadAnimJoint(node.content[i], joints[i]);
  }
}

/// Loads the per frame joint information.
/// @param node content to parse.
/// @param frame The frame to populate.
/// @param joints joint information.
void LoadFrameJoint(Node node, std::vector<ImportedAnimFrameJoint> &frame,
                    std::vector<ImportedAnimJoint> &joints) {
  std::istringstream ss(node.name);
  i32 jointIndex = 0;
  ss.ignore(5); // joint
  ss >> jointIndex;

  // Setup joints
  frame.resize(joints.size());

  for (i32 i = 0; i < node.content.size(); i++) {
    std::string line = node.content[i].c_str();
    if (line[0] == 'R') // Load rotation
    {
      f32 rotPitch, rotYaw, rotRoll, rotW;
      std::sscanf(line.c_str(), "R( %f %f %f %f )%*[^]", &rotPitch, &rotYaw,
                  &rotRoll, &rotW);

      frame[jointIndex].orient = glm::quat(rotW, rotPitch, rotYaw, rotRoll);
    }

    if (line[0] == 'S') // Load scale
    {
      f32 scaleX, scaleY, scaleZ;
      std::sscanf(line.c_str(), "S( %f %f %f )%*[^]", &scaleX, &scaleY,
                  &scaleZ);
    }

    if (line[0] == 'T') // Load position
    {
      f32 posX, posY, posZ;
      std::sscanf(line.c_str(), "T( %f %f %f )%*[^]", &posX, &posY, &posZ);
      frame[jointIndex].pos = glm::vec3(posX, posY, posZ);
    }
  }
}

/// Loads the frame and populates the joint information for the frame.
/// @param node content to parse.
/// @param frames The frames vector needs to be reserved in advance.
/// @param joints the joint vector needs to be reserved in advance.
/// @param baseFrame The base frame to populate based on the first anim frame.
/// This is used for exporting to MD5.
void LoadFrame(Node node,
               std::vector<std::vector<ImportedAnimFrameJoint>> &frames,
               std::vector<ImportedAnimJoint> &joints,
               std::vector<ImportedAnimFrameJoint> &baseFrame) {
  std::istringstream ss(node.name);
  i32 frameIndex = 0;
  ss.ignore(5); // frame
  ss >> frameIndex;

  for (i32 i = 0; i < node.children.size(); i++) {
    LoadFrameJoint(node.children[i], frames[frameIndex], joints);
  }

  // Copy the first animation frame to the base frame.
  baseFrame = frames[frameIndex];
}

/// Load all frames
/// @param node the content for each frame.
/// @param frames The frames vector needs to be reserved in advance.
/// @param joints the joint vector needs to be reserved in advance.
/// @param baseFrame The base frame to populate based on the first anim frame.
/// This is used for exporting to MD5.
void LoadFrames(Node node,
                std::vector<std::vector<ImportedAnimFrameJoint>> &frames,
                std::vector<ImportedAnimJoint> &joints,
                std::vector<ImportedAnimFrameJoint> &baseFrame) {
  for (i32 i = 0; i < node.children.size(); i++) {
    LoadFrame(node.children[i], frames, joints, baseFrame);
  }
}

/// The main entry point for loading an MD6 animation.
/// @param fileName The file to parse.
/// @return A full imported animation complete with joint information for each
/// frame.
ImportedAnimation MD6Model::LoadAnim(const char *fileName) {
  ImportedAnimation animation = ImportedAnimation();
  FileParser parser = FileParser();
  if (!parser.Open(fileName)) {
    std::cout << "Failed to load animation" << std::endl;
    return animation;
  }

  i32 numFrames = 0;
  i32 frameRate = 0;
  i32 numJoints = 0;

  parser.ExpectString("numFrames");
  numFrames = parser.ReadInt();
  animation.frames.resize(numFrames);

  parser.ExpectString("frameRate");
  animation.frameRate = parser.ReadInt();

  parser.ExpectString("numJoints");
  numJoints = parser.ReadInt();

  // We setup the joints in advance.
  animation.joints.resize(numJoints);
  animation.baseFrameJoints.resize(numJoints);

  parser.ExpectString("joints {");
  Node hierarchyNode = parser.ReadBraceContent();
  LoadHierarchy(hierarchyNode, animation.joints);

  parser.ExpectString("frames {");
  Node framesNode = parser.ReadBraceContent();
  LoadFrames(framesNode, animation.frames, animation.joints,
             animation.baseFrameJoints);

  // We export straight to MD5.

  // Get the filename.
  std::string exportFileName = String::GetFilename(fileName);

  // Replace the old extension.
  std::string exportedFileName =
      String::RemoveFileExtension(exportFileName).append(".md5anim");

  // Construct new path.
  std::string exportFilePath =
      std::string("exported/").append(exportedFileName);

  MD5Exporter::ExportAnimation(animation, exportFilePath);
  return animation;
}