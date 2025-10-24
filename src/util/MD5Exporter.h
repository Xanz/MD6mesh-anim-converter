//
// Created by Xanz on 23/10/2025.
//

#ifndef SOS_ENGINE_MD5EXPORTER_H
#define SOS_ENGINE_MD5EXPORTER_H
#include "../components/ImportedAnimation.h"
#include "../components/ImportedModel.h"

class MD5Exporter {
public:
  static void ExportMesh(ImportedModel model,
                         const std::string &exportedFilepath);
  static void ExportAnimation(ImportedAnimation *animation,
                              const std::string &exportedFilepath);

  static glm::quat ConvertQuatToMD5Format(const glm::quat &md6Quat);
};

#endif // SOS_ENGINE_MD5EXPORTER_H
