#pragma once
#include <string>
#include <unordered_map>
#include <vector>

class Indexer {
 public:
  void add(const std::string& file, const std::string& content);
  std::vector<std::pair<std::string, int>> search(const std::string& word) const;
  void save(const std::string& filepath) const;
  void load(const std::string& filepath);

 private:
  std::unordered_map<std::string, std::unordered_map<std::string, int>> index;
  std::vector<std::string> tokenize(const std::string& content) const;
};