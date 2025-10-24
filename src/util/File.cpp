#include "File.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <filesystem>
#include <iostream>

std::string base_path_s = "./base/";

bool File::Delete(const char *fileName) {
  if (Exists(fileName)) {
    if (!std::filesystem::remove(fileName)) {
      std::cout << "Failed to delete file: " << fileName << std::endl;;
      return false;
    }
  } else {
    std::cout << "Attempted to delete file that does not exist: "<< fileName << std::endl;
  }

  return true;
}

bool File::Exists(const char *fileName) {
  return std::filesystem::exists(fileName);
}
bool File::DirectoryExists(std::string filepath) {
  std::filesystem::path path(filepath);
  std::filesystem::path parent_path = path.parent_path();
  return !parent_path.empty() && std::filesystem::exists(parent_path);
}

bool File::CreateDirectory(std::string filepath) {
  std::filesystem::path path(filepath);
  std::filesystem::path parent_path = path.parent_path();
  try {
    std::filesystem::create_directories(parent_path);
  } catch (const std::filesystem::filesystem_error &e) {
    std::cout << "Error creating directory: " << e.what() << std::endl;
    return false;
  }

  return true;
}
