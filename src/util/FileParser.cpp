#include "FileParser.h"

#include <iostream>

/// Opens a file and stores an internal reference ready to be used for future
/// parsing.
/// @param filename The filename and path to open.
/// @return True if the file is open.
bool FileParser::Open(const std::string &filename) {
  m_File = std::ifstream(filename);
  if (!m_File.is_open()) {
    std::cout << "Failed to open file %s: " << filename << std::endl;
    return false;
  }

  return true;
}

/// Closes the active file.
void FileParser::Close() { m_File.close(); }

/// Will search the current file and stop when it finds the string. This will
/// not consume the found string allowing you to perform a read token etc.
/// @param token The string to search for.
void FileParser::ExpectString(const std::string &token) {
  std::streampos lastPos;
  std::string line;

  while (true) {
    lastPos = m_File.tellg();
    if (!std::getline(m_File, line))
      break; // End of file

    line = Trim(line);
    if (line.empty())
      continue;

    if (line.rfind(token, 0) == 0) {
      // Rewind so ReadToken() can read this line
      m_File.seekg(lastPos);
      break;
    }
  }
}

/// This can be used to return the value next to the token.
/// @return The value found next to the token.
std::string FileParser::ReadToken() {
  std::string line;
  if (!std::getline(m_File, line))
    return ""; // EOF or error

  line = Trim(line);
  if (line.empty())
    return "";

  std::istringstream iss(line);
  std::string key, value;
  // read first two tokens
  iss >> key >> value;

  return value; // Return the second token
}

/// Returns the token value as f32.
/// @return Returns the value token converted to f32
f32 FileParser::ReadFloat() { return static_cast<f32>(std::stof(ReadToken())); }

/// Parses all the content within a brace in a node format. This also handles
/// sub brace content and will return them as children.
/// @return Returns a node that contains all data within the active parser.
Node FileParser::ReadBraceContent() {
  Node root;
  std::string line;
  bool firstBlockFound = false;
  while (true) {
    const std::streampos lastPos = m_File.tellg();
    if (!std::getline(m_File, line))
      break; // End of file
    line = Trim(line);
    if (line.empty())
      continue;

    // First block
    if (!firstBlockFound && line.find('{') != std::string::npos) {
      root.name = line;
      firstBlockFound = true;
      continue;
    } else if (line.find('}') != std::string::npos) {
      // End of this block
      break;
    } else {
      root.content.push_back(line);
    }

    if (firstBlockFound && line.find('{') != std::string::npos) {
      // Rewind so that the current block is parsed.
      m_File.seekg(lastPos);
      root.children.push_back(ParseBraceContent(line, true));
      continue;
    }
  }

  return root;
}

/// Returns the token value as i32.
/// @return Returns the value token converted to i32
i32 FileParser::ReadInt() { return static_cast<i32>(std::stoi(ReadToken())); }

/// Used internally by ReadBraceContent, It is typically used for children to
/// perform node generation.
/// @param name The name of the node, for example mesh { etc
/// @param firstPass Used to determine how many passes.
/// @return A node with any children node data.
Node FileParser::ParseBraceContent(const std::string &name, bool firstPass) {
  Node node;
  node.name = name;
  bool skipLine = firstPass;
  std::string line;
  while (std::getline(m_File, line)) {
    line = Trim(line);
    if (line.empty())
      continue;

    if (!firstPass && line.find('{') != std::string::npos) {
      node.children.push_back(ParseBraceContent(line, false));
    } else if (line.find('}') != std::string::npos) {
      // End of this block
      break;
    } else if (!firstPass) {
      node.content.push_back(line);
    }

    // We come through the first time and then disable first pass.
    // In children we don't pass first pass.
    if (skipLine) {
      firstPass = false;
    }
  }

  return node;
}

/// Used to snip whitespace from the start of a line so it's easier to parse
/// later.
/// @param line
/// @return The input line without whitespace at the start.
std::string FileParser::Trim(const std::string &line) {
  const size_t a = line.find_first_not_of(" \t\r\n");
  if (a == std::string::npos)
    return "";
  const size_t b = line.find_last_not_of(" \t\r\n");
  return line.substr(a, b - a + 1);
}
