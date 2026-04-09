#include "core/metadata.h"

#include <algorithm>
#include <fstream>
#include <unordered_set>

void Metadata::scan(const std::vector<std::string>& files) {
  timestamps.clear();

  for (const auto& file : files) {
    timestamps[file] = std::filesystem::last_write_time(file);
  }
};

bool Metadata::is_changed(const std::vector<std::string>& files) const {
  const std::unordered_set<std::string> file_set(files.begin(), files.end());

  for (const auto& file : files) {
    auto it = timestamps.find(file);
    if (it == timestamps.end())
      return true;  // new file
    if (std::filesystem::last_write_time(file) != it->second)
      return true;  // modified file
  }

  for (const auto& [name, _] : timestamps)
    if (!file_set.count(name))
      return true;

  return false;
}

void Metadata::save(const std::string& filepath) const {
  std::ofstream out(filepath);
  for (const auto& [name, time] : timestamps) {
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(time.time_since_epoch()).count();
    out << name << "\n" << ns << "\n";
  }
}

void Metadata::load(const std::string& filepath) {
  std::ifstream in(filepath);
  std::string name;
  long long ns;
  while (std::getline(in, name) && in >> ns) {
    in.ignore();
    timestamps[name] = std::filesystem::file_time_type(std::chrono::nanoseconds(ns));
  }
}