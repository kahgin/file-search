#include "core/file_walker.h"
#include <filesystem>

std::vector<std::string> FileWalker::walk(const std::string &path) { // traverse the directory 
    std::vector<std::string> files;
    for (const auto& entry : std::filesystem::recursive_directory_iterator(path)) {
        if (entry.is_regular_file()) {
            files.push_back(entry.path().string());
        }
    }
    return files;
};
