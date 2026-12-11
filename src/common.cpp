#include "common.hpp"

#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

bool IsValidId(const std::string& id) {
    if (id.empty() || id.size() > 32) return false;
    for (char c : id)
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '-'))
            return false;
    return true;
}

std::vector<std::string> ListJsonFiles(const std::string& dir,
                                       std::vector<std::string>& errors) {
    std::vector<std::string> files;
    std::error_code ec;
    if (!fs::exists(dir, ec)) {
        errors.push_back(dir + ": folder not found (run from the project root)");
        return files;
    }
    for (const auto& entry : fs::recursive_directory_iterator(dir, ec))
        if (entry.is_regular_file() && entry.path().extension() == ".json")
            files.push_back(entry.path().generic_string());
    std::sort(files.begin(), files.end());
    return files;
}
