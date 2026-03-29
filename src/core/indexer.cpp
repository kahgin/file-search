#include "core/indexer.h"
#include <sstream>
#include <fstream>
#include <algorithm>
#include <cctype>

void Indexer::add(const std::string &file, const std::string &content)
{
  std::stringstream ss(content);
  std::string word;

  while (ss >> word)
  {
    std::transform(word.begin(), word.end(), word.begin(), ::tolower);
    word.erase(std::remove_if(word.begin(), word.end(), ::ispunct), word.end());

    auto &files = index[word];

    if (std::find(files.begin(), files.end(), file) == files.end())
    {
      index[word].push_back(file);
    }
  }
};

std::vector<std::string> Indexer::search(const std::string &word)
{
  if (index.find(word) != index.end())
  {
    return index[word];
  }
  return {};
};

void Indexer::save(const std::string &filepath) const
{
  std::ofstream out(filepath);

  for (const auto &pair : index)
  {
    out << pair.first;

    for (const auto &file : pair.second)
    {
      out << "|" << file;
    }
    out << "\n";
  }
}

void Indexer::load(const std::string &filepath)
{
  std::ifstream in(filepath);
  std::string line;

  index.clear();

  while(std::getline(in, line)) {
    std::stringstream ss(line);
    std::string word;
    std::getline(ss, word, '|');

    std::string file;
    while (std::getline(ss, file, '|'))
    {
      index[word].push_back(file);
    }
  }
}