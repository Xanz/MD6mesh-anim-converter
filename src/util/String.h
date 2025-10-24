#pragma once
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../util/Types.h"
#include <iostream>

class String {
public:
  static i32 Length(const char *value);

  static bool Compare(const char *value, const char *value2);

  static f32 ToFloat(const char *value);

  static i32 ToInt(const char *value);

  static const char *Split(char *value, const char *delim);

  static char *Copy(const char *value);

  static char *CopyLength(const char *value, const unsigned long length);

  static char *Find(char *value, i32 character);

  static bool Find(std::string content, std::string value);

  static std::string RemoveFileExtension(std::string fileName);

  static std::string GetFilename(const std::string &filepath);
};
