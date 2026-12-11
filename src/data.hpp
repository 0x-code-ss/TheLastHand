#pragma once
#include <map>
#include <string>
#include <vector>

// Plain structs that mirror the JSON files in data/. No raylib needed, so the
// validators can run without a window. See the examples/ folder ("Adding an enemy").

struct EnemyDef {
    std::string id;                  // unique, [a-z0-9_-]
    std::string name;                // shown to the player
    std::string author = "unknown";
    std::string file;                // where it was loaded from (for messages)
    float speed = 60.0f;             // pixels per second
    int   hp = 10;
    float armor = 0.0f;              // flat damage removed from every hit (see "Damage" below)
    // Per damage type: 0.5 = takes 50% less, -0.5 = takes 50% more. Keys are damage type ids
    // (data/damage_types). Missing type = 0. New kinds of resistance can be added here later.
    std::map<std::string, float> resist;
    int   coins = 1;                 // coins the player gets when it is killed (kills only)
    float radius = 10.0f;            // body size in pixels (also the sprite size / 2)
    int   color[3] = {178, 34, 34};  // fallback colour when there is no sprite
};

// Damage (the Enemy track implements it in Enemy::TakeDamage):
//   dealt = max(kMinDamageDealt, damage * (1 - resist[damage_type]) - armor)
// so armor can shrink a weak hit down to 1, but never to 0.
constexpr float kMinDamageDealt = 1.0f;

// Validation limits (the docs quote them).
constexpr float kMinEnemySpeed = 10.0f,  kMaxEnemySpeed = 400.0f;
constexpr int   kMinEnemyHp = 1,         kMaxEnemyHp = 10000;
constexpr int   kMaxEnemyCoins = 1000;
constexpr float kMaxEnemyArmor = 100.0f;
constexpr float kMinResist = -1.0f, kMaxResist = 0.9f;
constexpr float kMinEnemyRadius = 4.0f,  kMaxEnemyRadius = 30.0f;

// Loads one enemy file. Throws std::runtime_error with a message that starts
// with the file name if the file is missing or malformed.
EnemyDef LoadEnemyFile(const std::string& file);

// Loads every *.json under dir (subfolders included), sorted by path. Files
// that fail to load are skipped and described in `errors`.
std::vector<EnemyDef> LoadAllEnemies(const std::string& dir,
                                     std::vector<std::string>& errors);

// Checks enemies against the rules in the examples/ folder. Returns one readable message
// per problem. If `valid` is not null it receives the enemies without problems
// (a duplicate id invalidates the later file).
std::vector<std::string> ValidateEnemies(const std::vector<EnemyDef>& defs,
                                         std::vector<EnemyDef>* valid = nullptr);

// Returns the enemy with this id (throws if not found).
const EnemyDef& FindEnemy(const std::vector<EnemyDef>& defs, const std::string& id);
