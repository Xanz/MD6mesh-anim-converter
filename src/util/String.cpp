#include "String.h"
#include <filesystem>
#include <string.h>

char *strndup(const char *src, size_t size) {
  size_t len = strlen(src);
  if (len > size) {
    char *retbuf;
    if ((retbuf = (char *)malloc(1 + size)) != NULL) {
      memcpy(retbuf, src, size);
      retbuf[size] = '\0';
    }
    return retbuf;
  }
  return strdup(src);
}

i32 String::Length(const char *value) { return strlen(value); }

bool String::Compare(const char *value, const char *value2) {
  bool result = false;

  // Compares the string values
  if (strcmp(value, value2) == 0) {
    result = true;
  }

  return result;
}

f32 String::ToFloat(const char *value) {
  char *endptr;
  f32 result = strtof(value, &endptr);

  if (String::Compare(value, endptr)) {
    std::cout << "Failed to convert number." << std::endl;
  }

  return result;
}

i32 String::ToInt(const char *value) { return atoi(value); }

const char *String::Split(char *value, const char *delim) {
  return strtok(value, delim);
}

char *String::Copy(const char *value) {
  char *result = strdup(value);
  if (result == NULL) {
   std::cout << "Failed to copy string." << std::endl;
  }
  return result;
}

char *String::CopyLength(const char *value, const unsigned long length) {
  char *result = strndup(value, length);
  if (result == NULL) {
    std::cout << "Failed to copy string." << std::endl;
  }
  return result;
}

char *String::Find(char *value, i32 character) {
  char *result = strchr(value, character);
  if (result == NULL) {
    std::cout << "Failed to find character." << std::endl;
  }
  return result;
}

bool String::Find(std::string content, std::string value) {
  if (content.rfind(value, 0) == 0) {
    return true;
  }

  return false;
}

std::string String::RemoveFileExtension(std::string fileName) {
  std::filesystem::path path(fileName);
  return path.replace_extension("").string();
}

std::string String::GetFilename(const std::string &filepath) {
  return std::filesystem::path(filepath).filename().string();
}
