#pragma once
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

class Metadata {
 public:
  void scan(const std::vector<std::string>& files);
  bool is_changed(const std::vector<std::string>& files) const;
  void save(const std::string& filepath) const;
  void load(const std::string& filepath);

 private:
  std::unordered_map<std::string, std::filesystem::file_time_type> timestamps;
};