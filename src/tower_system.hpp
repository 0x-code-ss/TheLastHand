#pragma once
#include "assets.hpp"
#include "game_state.hpp"

// CONTRACT: tower logic. Owner: Tower track. Implement in tower_system.cpp.

// Final numbers for one tower: level stats from the data file, times card buffs
// (globalMods x typeMods[tower id]) and the tower's own merge bonus. Already implemented so
// everyone computes stats the same way (range circles, tooltips, targeting, damage).
struct TowerStats {
    float damage, range, fireRate;
    float splashRadius, slowFactor, slowDuration;
    float projectileSpeed;
};
TowerStats EffectiveStats(const GameState& state, const Tower& tower);

// --- changes the card system asks for -----------------------------------------------

// Raises the tower on `slot` by one level. False (nothing changes) if the slot is out of range,
// empty, or the tower is already at kTowerLevels.
bool LevelUpTower(GameState& state, int slot);

// True if two towers can merge: different valid slots, both hold a tower, same tower type, same
// level, and that level is below kTowerLevels.
bool CanMerge(const GameState& state, int slotA, int slotB);

// Merges tower B into tower A: A goes up one level, B's slot becomes empty. Then, with chance
// `merge.bonusChance` (roll with state.rng), A.bonus.<merge.bonusStat> *= merge.bonusValue, never above
// kMaxMergeBonus (bonuses stack up to that cap).
// False (nothing changes) if CanMerge() is false.
bool MergeTowers(GameState& state, int slotA, int slotB, const Effect& merge);

// Turns the tower on `slot` into tower type `towerId`, keeping its level and bonus; cooldown = 0.
// False (nothing changes) if the slot is empty, or the id is unknown or the same type.
bool ChangeTowerType(GameState& state, int slot, const std::string& towerId);

// --- called every frame by the game loop ----------------------------------------------

// Does nothing unless phase == Wave. For every tower in slot order: count its cooldown down;
// if ready, pick the target (the living enemy within range that has DistanceTravelled() the
// largest; a tie goes to the earlier one in state.enemies) and shoot. A hit calls
// Enemy::TakeDamage(damage, def->damageType) and, if slowFactor > 0, ApplySlow. With
// splashRadius > 0 every living enemy within that radius of the target is hit too, each with the full hit
// (armor and resist apply per enemy). Distances are measured to the enemy centre. Then
// cooldown = 1 / fireRate, and record the shot (shotX, shotY, shotFlash) for the tracer.
// Does not remove dead enemies (UpdateEnemies does). projectile_speed is not used yet.
void UpdateTowers(GameState& state, float dt);

// Draws every tower: sprite "tower_<id>" (assets.DrawSprite) if it exists, else a shape in
// the tower's colour, plus something that shows its level (1 to 3).
void DrawTowers(const GameState& state, const Assets& assets);
