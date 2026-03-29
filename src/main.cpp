#include "core/file_walker.h"
#include "core/indexer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>

int main(int argc, char *argv[])
{
  std::string path = "./test_data";
  std::string query = "report";

  if (argc > 1)
    path = argv[1];
  if (argc > 2)
    query = argv[2];

  FileWalker walker;
  Indexer indexer;

  if (std::filesystem::exists("index.txt"))
  {
    indexer.load("index.txt");
  }
  else
  {
    auto files = walker.walk(path);

    for (const auto &file : files)
    {
      std::ifstream in(file);
      std::stringstream buffer;
      buffer << in.rdbuf();
      std::string content = buffer.str();
      indexer.add(file, content);
    }

    auto results = indexer.search(query);

    for (const auto &result : results)
    {
      std::cout << result << std::endl;
    }
    indexer.save("index.txt");
  }

  return 0;
}