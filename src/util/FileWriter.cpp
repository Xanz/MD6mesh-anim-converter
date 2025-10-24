//
// Created by Xanz on 23/10/2025.
//

#include "FileWriter.h"

#include <iostream>

#include "File.h"

/// Opens the file to write to.
/// @param fileName filename of the file to open, this is relative based on the
/// base directory path.
/// @param forceDelete If you would like to generate a fresh copy of the file.
/// @return If false the file failed to open.
bool FileWriter::Open(const std::string &fileName, const bool forceDelete) {
  const std::string filepath = std::string(base_path_s).append(fileName);

  // Check if the directory exists if not create it.
  if (!File::DirectoryExists(filepath)) {
    File::CreateDirectory(filepath);
  }

  // Delete the file if it already exists and is set to force delete.
  if (File::Exists(filepath.c_str()) && forceDelete) {
    File::Delete(filepath.c_str());
  }

  m_File.open(filepath);
  return m_File.is_open();
}

/// Closes the active file handle.
void FileWriter::Close() {
  if (m_File.is_open()) {
    m_File.close();
  } else {
    std::cout << "Failed to close file, as file is already closed!" << std::endl;
  }
}