#pragma once
#include <string>
#include <vector>

// A kind of damage: "physical", "fire", "ice"... One JSON file per kind in data/damage_types.
// Towers deal one kind (tower "damage_type"); enemies may resist or fear some kinds
// (enemy "resist"). New kinds are added by adding a file; no code change. No raylib needed.
struct DamageTypeDef {
    std::string id;                  // unique, [a-z0-9_-]
    std::string name;
    std::string author = "unknown";
    std::string file;
    int color[3] = {255, 255, 255};  // for damage numbers, tracers and UI
};

DamageTypeDef LoadDamageTypeFile(const std::string& file);
std::vector<DamageTypeDef> LoadAllDamageTypes(const std::string& dir,
                                              std::vector<std::string>& errors);
std::vector<std::string> ValidateDamageTypes(const std::vector<DamageTypeDef>& defs,
                                             std::vector<DamageTypeDef>* valid = nullptr);
