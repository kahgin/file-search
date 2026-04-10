#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>
#include <algorithm>

#include "core/file_walker.h"
#include "core/indexer.h"
#include "core/metadata.h"

int main(int argc, char* argv[]) {
  std::string path = "./test_data";
  std::string query;

  if (argc > 1)
    path = argv[1];
  for (int i = 2; i < argc; i++) {
    if (i > 2)
      query += " ";
    query += argv[i];
  }

  FileWalker walker;
  Indexer indexer;
  Metadata meta;

  auto files = walker.walk(path);

  bool has_index = std::filesystem::exists("index.txt");
  bool has_meta = std::filesystem::exists("meta.txt");

  if (has_meta)
    meta.load("meta.txt");

  bool changed = !has_index || !has_meta || meta.is_changed(files);

  if (changed) {
    for (const auto& file : files) {
      std::ifstream in(file);
      indexer.add(file, std::string(std::istreambuf_iterator<char>(in), {}));
    }
    indexer.save("index.txt");
    meta.scan(files);
    meta.save("meta.txt");
    std::cout << (has_index ? "CHANGED\n" : "FIRST RUN\n");
  } else {
    indexer.load("index.txt");
    std::cout << "NO CHANGE\n";
  }

  // Search for the query and print results
  std::istringstream qs(query);
  std::string term;
  std::map<std::string, int> scores;

  while (qs >> term) {
    for (const auto& [file, count] : indexer.search(term))
      scores[file] += count;
  }

  std::vector<std::pair<std::string, int>> ranked(scores.begin(), scores.end());
  std::sort(ranked.begin(), ranked.end(),
            [](const auto& a, const auto& b) { return a.second > b.second; });

  for (size_t i = 0; i < ranked.size(); i++)
    std::cout << i + 1 << ". " << ranked[i].first << " (" << ranked[i].second << ")\n";

  return 0;
}