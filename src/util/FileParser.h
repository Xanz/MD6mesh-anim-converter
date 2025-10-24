#pragma once
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <array>
#include <filesystem>
#include "../util/Types.h"

struct Node {
  std::string name;
  std::string header;
  std::vector<std::string> content;
  std::vector<Node> children;
};

class FileParser {
public:
  bool Open(const std::string &filename);
  void Close();

  void ExpectString(const std::string &token);

  std::string ReadToken();

  i32 ReadInt();

  f32 ReadFloat();

  Node ReadBraceContent();

  /// Checks if the file is at the end.
  /// @return True if the file has reached the end.
  bool IsEnd() {
    if (m_File.peek() != EOF) {
      return false;
    } else {
      return true;
    }
  }

private:
  Node ParseBraceContent(const std::string &name, bool firstPass);
  static std::string Trim(const std::string &line);

  std::ifstream m_File;
};
