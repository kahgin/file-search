#include "core/indexer.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

void Indexer::add(const std::string& file, const std::string& content) {
  for (const auto& word : tokenize(content)) {
    index[word][file]++;
  }
}

std::vector<std::pair<std::string, int>> Indexer::search(const std::string& word) const {
  // normalize
  std::string normalized = word;
  std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::tolower);
  normalized.erase(std::remove_if(normalized.begin(), normalized.end(),
                                  [](unsigned char c) { return !std::isalnum(c); }),
                   normalized.end());

  auto it = index.find(normalized);
  if (it == index.end())
    return {};

  std::vector<std::pair<std::string, int>> ranked(it->second.begin(), it->second.end());
  std::sort(ranked.begin(), ranked.end(),
            [](const auto& a, const auto& b) { return a.second > b.second; });

  std::vector<std::pair<std::string, int>> results;
  for (const auto& [file, count] : ranked)
    results.push_back({file, count});
  return results;
}

void Indexer::save(const std::string& filepath) const {
  std::ofstream out(filepath);

  for (const auto& pair : index) {
    out << pair.first;

    for (const auto& [file, count] : pair.second) {
      out << "|" << file << ":" << count;
    }
    out << "\n";
  }
}

void Indexer::load(const std::string& filepath) {
  std::ifstream in(filepath);
  std::string line;

  index.clear();

  while (std::getline(in, line)) {
    std::stringstream ss(line);
    std::string word;
    std::getline(ss, word, '|');

    std::string entry;
    while (std::getline(ss, entry, '|')) {
      if (entry.empty())
        continue;
      auto colon = entry.find(':');
      if (colon == std::string::npos)
        continue;
      index[word][entry.substr(0, colon)] = std::stoi(entry.substr(colon + 1));
    }
  }
}

std::vector<std::string> Indexer::tokenize(const std::string& content) const {
  std::vector<std::string> tokens;
  std::stringstream ss(content);
  std::string word;

  while (ss >> word) {
    std::transform(word.begin(), word.end(), word.begin(), ::tolower);
    word.erase(
        std::remove_if(word.begin(), word.end(), [](unsigned char c) { return !std::isalnum(c); }),
        word.end());

    if (!word.empty())
      tokens.push_back(word);
  }

  return tokens;
}
