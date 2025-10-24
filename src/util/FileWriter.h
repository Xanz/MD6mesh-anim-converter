//
// Created by Xanz on 23/10/2025.
//

#ifndef SOS_ENGINE_FILEWRITER_H
#define SOS_ENGINE_FILEWRITER_H
#include <fstream>
#include <format>
#include <string>

/**
 * Used to write to files.
 */
class FileWriter {
public:
  bool Open(const std::string &fileName, const bool forceDelete);
  void Close();

  /// Used to write a raw line to the currently open file.
  /// @tparam Args Variables to print
  /// @param format The string to print this can include variable types.
  /// @param argstemplate <typename... Args> Variables to print
  template <typename... Args>
  void WriteLine(const std::string &format, Args &&...args) {
    if (m_File.is_open()) {
      const std::string line =
          std::vformat(format, std::make_format_args(args...));
      m_File << line << "\n";
    }
  }

private:
  std::ofstream m_File;
};

#endif // SOS_ENGINE_FILEWRITER_H
