#pragma once
#include <string>

extern std::string base_path_s;

class File {
public:
  static bool Delete(const char *fileName);

  static bool Exists(const char *fileName);

  static bool DirectoryExists(std::string filepath);

  static bool CreateDirectory(std::string filepath);
};
