#pragma once
#include <string>
#include <unordered_map>
#include <vector>

class Indexer
{
public:
    void add(const std::string &file, const std::string &content);
    std::vector<std::string> search(const std::string &word);
    void save(const std::string &filepath) const;
    void load(const std::string &filepath);

private:
    std::unordered_map<std::string, std::vector<std::string>> index;
    
};