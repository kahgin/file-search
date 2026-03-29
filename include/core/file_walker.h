#pragma once
#include <vector>
#include <string>

class FileWalker
{
public:
    std::vector<std::string> walk(const std::string& path);
};