#pragma once
#include <string>
#include <vector>

// A run is an ordered list of levels played back to back. Everything the player has
// (towers, cards, jokers, coins) carries over from one level to the next.
// One JSON file per run in data/runs. No raylib needed.
struct RunDef {
    std::string id;                  // unique, [a-z0-9_-]
    std::string name;
    std::string author = "unknown";
    std::string file;
    std::vector<std::string> levels; // level ids, in play order
    int offerCount = 3;              // cards offered after a wave and after a level
};

constexpr int kMaxRunLevels = 20;
constexpr int kMinOfferCount = 1, kMaxOfferCount = 5;

RunDef LoadRunFile(const std::string& file);
std::vector<RunDef> LoadAllRuns(const std::string& dir, std::vector<std::string>& errors);
std::vector<std::string> ValidateRuns(const std::vector<RunDef>& defs,
                                      std::vector<RunDef>* valid = nullptr);
