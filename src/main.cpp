#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

#include "core/file_walker.h"
#include "core/indexer.h"
#include "core/metadata.h"

int main(int argc, char* argv[]) {
  std::string path = "./test_data";
  std::string query = "report";

  if (argc > 1)
    path = argv[1];
  if (argc > 2)
    query = argv[2];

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
  auto results = indexer.search(query);

  for (size_t i = 0; i < results.size(); i++)
    std::cout << i + 1 << ". " << results[i].first << " (" << results[i].second << ")\n";

  return 0;
}