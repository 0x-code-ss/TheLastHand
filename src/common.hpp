#pragma once
#include <set>
#include <string>
#include <stdexcept>
#include <vector>

// Small helpers shared by the data loaders. No raylib needed.

// Ids are used in file names and on the command line: 1-32 characters from
// a-z, 0-9, '_' and '-'.
bool IsValidId(const std::string& id);

// Every *.json file under `dir` (subfolders included), sorted by path.
// If the folder does not exist, a message is appended to `errors`.
std::vector<std::string> ListJsonFiles(const std::string& dir,
                                       std::vector<std::string>& errors);

// Loads every JSON file in `dir` with `load(file) -> T`. Files that throw are
// skipped and their message is appended to `errors`.
template <class T, class LoadFn>
std::vector<T> LoadAllFrom(const std::string& dir, std::vector<std::string>& errors,
                           LoadFn load) {
    std::vector<T> out;
    for (const auto& file : ListJsonFiles(dir, errors)) {
        try {
            out.push_back(load(file));
        } catch (const std::exception& e) {
            errors.push_back(e.what());
        }
    }
    return out;
}

// Runs `validateOne(item, errors)` on each item and rejects duplicate ids.
// Items need `id` and `file` members. If `valid` is not null it receives the
// items without problems (a duplicate id invalidates the later file).
template <class T, class ValidateFn>
std::vector<std::string> ValidateSet(const std::vector<T>& items, const std::string& kind,
                                     ValidateFn validateOne, std::vector<T>* valid) {
    std::vector<std::string> err;
    std::set<std::string> seen;
    if (valid) valid->clear();
    for (const auto& item : items) {
        size_t before = err.size();
        validateOne(item, err);
        if (!seen.insert(item.id).second)
            err.push_back(item.file + ": id '" + item.id + "' is already used by another " + kind);
        if (valid && err.size() == before) valid->push_back(item);
    }
    return err;
}
