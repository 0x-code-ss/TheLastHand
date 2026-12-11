#pragma once
#include <string>
#include <vector>

// CONTRACT: towers. Owner of the logic: Tower track (see tower_system.hpp).
// Data format: data/towers/<id>.json, described in the examples/ folder.
// No raylib needed in this file.

constexpr int kTowerLevels = 3;   // every tower has exactly 3 levels

// Stats of one tower level, straight from the JSON file.
struct TowerLevelStats {
    float damage = 1.0f;          // hp removed per hit
    float range = 100.0f;         // pixels
    float fireRate = 1.0f;        // shots per second
    float splashRadius = 0.0f;    // 0 = hits one enemy; >0 = hits all enemies within this radius
    float slowFactor = 0.0f;      // 0 = no slow; 0.4 = target moves 40% slower
    float slowDuration = 0.0f;    // seconds the slow lasts
};

struct TowerDef {
    std::string id;               // unique, [a-z0-9_-]
    std::string name;
    std::string author = "unknown";
    std::string file;
    int   color[3] = {60, 120, 200};   // fallback colour when there is no sprite
    std::string damageType = "physical";   // an id from data/damage_types
    float projectileSpeed = 400.0f;    // pixels per second; 0 = instant hit
    std::vector<TowerLevelStats> levels;   // exactly kTowerLevels entries, level 1 first
};

// Multipliers on a tower's stats. 1.0 = no change. Used for card buffs and for merge bonuses.
struct StatMods {
    float damage = 1.0f;
    float range = 1.0f;
    float fireRate = 1.0f;
};

// A tower standing on a slot. Runtime data. Towers are created at level start (from the level file) and changed by cards.
struct Tower {
    const TowerDef* def = nullptr;   // points into GameData (never changes during a run)
    int level = 1;                   // 1..kTowerLevels
    StatMods bonus;                  // permanent bonuses kept from lucky merges (1.0 = none)
    float cooldown = 0.0f;           // seconds until it may shoot again
    // Last shot, kept only so DrawTowers can draw a short tracer line.
    float shotX = 0.0f, shotY = 0.0f;   // where it hit
    float shotFlash = 0.0f;             // seconds the tracer stays visible
};

// A merge bonus never takes a tower past this multiplier on any one stat (bonuses stack, up to the cap).
constexpr float kMaxMergeBonus = 2.0f;

// Validation limits (the docs quote them).
constexpr float kMaxTowerDamage = 1000.0f;
constexpr float kMinTowerRange = 20.0f, kMaxTowerRange = 600.0f;
constexpr float kMinTowerFireRate = 0.1f, kMaxTowerFireRate = 20.0f;
constexpr float kMaxTowerSplash = 200.0f;
constexpr float kMaxTowerSlowFactor = 0.9f;
constexpr float kMaxTowerSlowDuration = 10.0f;
constexpr float kMaxProjectileSpeed = 2000.0f;

TowerDef LoadTowerFile(const std::string& file);
std::vector<TowerDef> LoadAllTowers(const std::string& dir, std::vector<std::string>& errors);
std::vector<std::string> ValidateTowers(const std::vector<TowerDef>& defs,
                                        std::vector<TowerDef>* valid = nullptr);
