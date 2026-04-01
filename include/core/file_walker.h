#pragma once
#include <string>
#include <vector>

class FileWalker {
 public:
  std::vector<std::string> walk(const std::string& path);
};