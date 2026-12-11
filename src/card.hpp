#pragma once
#include <string>
#include <vector>

// CONTRACT: cards. Owner of the logic: Card track (see card_system.hpp).
// Data format: data/cards/<id>.json, described in the examples/ folder.
// No raylib needed in this file.
//
// A card is a list of effects, and belongs to a pool. A pool is a deck the game draws
// from at a certain moment:
//   "wave"       offered after each cleared wave (level up, merge, change type, buffs)
//   "level_end"  offered after each cleared level (jokers: strong run-long multipliers)
// New pools can be added later (the value is just a name; the game decides when to draw).
//
// Effect kinds (everything the card system does is built from these):
//
//   buff         target = tower id | "all"      Multiplies a stat of that tower type (or all),
//                stat = damage | range | fire_rate,  value = multiplier (1.25 = +25%).
//   level_up     target = tower id | "any"      Raises one tower of that type by one level
//                                               (max kTowerLevels). The player picks which one.
//   merge        target = tower id | "any"      The player merges two towers of that type that
//                                               have the same level, into one a level higher.
//                bonus_chance = 0..1,           A merge beats a plain level up: with this chance
//                bonus_stat = damage|range|fire_rate,  the merged tower also keeps a permanent
//                bonus_value = multiplier       bonus (bonus_value on bonus_stat).
//   change_tower target = tower id | "any"      Turns one tower of type `target` into type `to`
//                to = tower id                  (it keeps its level).
//   coin_mult    value = multiplier             Multiplies the coins earned per kill.
//
// Cards are permanent for the rest of the run (buffs and coin_mult stack by multiplying).
// Jokers: at most kMaxJokers at once. The same joker can be offered again, but a second copy does not
// stack: picking one you already hold does nothing.

enum class EffectType { Buff, LevelUp, Merge, ChangeTower, CoinMult };
enum class BuffStat { Damage, Range, FireRate };

constexpr const char* kPoolWave = "wave";
constexpr const char* kPoolLevelEnd = "level_end";
constexpr int kMaxJokers = 5;   // jokers held at once (cards picked from the level_end pool)

struct Effect {
    EffectType type = EffectType::Buff;
    std::string target;                 // tower id, "all" (buff only), "any" (not buff, not coin_mult)
    BuffStat stat = BuffStat::Damage;   // buff: which stat
    float value = 1.0f;                 // buff and coin_mult: multiplier
    std::string to;                     // change_tower: the new tower id
    float bonusChance = 0.0f;           // merge: 0..1
    BuffStat bonusStat = BuffStat::Damage;   // merge: stat that gets the bonus
    float bonusValue = 1.0f;            // merge: multiplier for the bonus
};

struct CardDef {
    std::string id;                     // unique, [a-z0-9_-]
    std::string name;
    std::string description;            // one line shown on the card
    std::string author = "unknown";
    std::string file;
    std::string pool = kPoolWave;       // which deck it is drawn from
    int weight = 1;                     // how often it is drawn, 1-10 (higher = more often)
    std::vector<Effect> effects;        // 1-4 effects, applied in order
};

constexpr int   kMaxCardEffects = 4;
constexpr int   kMaxCardWeight = 10;
constexpr float kMinBuffValue = 0.1f, kMaxBuffValue = 5.0f;

CardDef LoadCardFile(const std::string& file);
std::vector<CardDef> LoadAllCards(const std::string& dir, std::vector<std::string>& errors);
std::vector<std::string> ValidateCards(const std::vector<CardDef>& defs,
                                       std::vector<CardDef>* valid = nullptr);
