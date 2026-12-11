#include "tower_system.hpp"


TowerStats EffectiveStats(const GameState& state, const Tower& tower) {
    const TowerLevelStats& base = tower.def->levels[tower.level - 1];
    StatMods m = state.globalMods;
    auto it = state.typeMods.find(tower.def->id);
    if (it != state.typeMods.end()) {
        m.damage *= it->second.damage;
        m.range *= it->second.range;
        m.fireRate *= it->second.fireRate;
    }
    m.damage *= tower.bonus.damage;
    m.range *= tower.bonus.range;
    m.fireRate *= tower.bonus.fireRate;
    return TowerStats{base.damage * m.damage,       base.range * m.range,
                      base.fireRate * m.fireRate,   base.splashRadius,
                      base.slowFactor,              base.slowDuration,
                      tower.def->projectileSpeed};
}

bool LevelUpTower(GameState& state, int slot) {
    (void)state; (void)slot;
    // TODO(tower): see tower_system.hpp.
    return false;
}

bool CanMerge(const GameState& state, int slotA, int slotB) {
    (void)state; (void)slotA; (void)slotB;
    // TODO(tower): see tower_system.hpp.
    return false;
}

bool MergeTowers(GameState& state, int slotA, int slotB, const Effect& merge) {
    (void)state; (void)slotA; (void)slotB; (void)merge;
    // TODO(tower): see tower_system.hpp.
    return false;
}

bool ChangeTowerType(GameState& state, int slot, const std::string& towerId) {
    (void)state; (void)slot; (void)towerId;
    // TODO(tower): see tower_system.hpp.
    return false;
}

void UpdateTowers(GameState& state, float dt) {
    (void)state; (void)dt;
    // TODO(tower): see tower_system.hpp.
}

void DrawTowers(const GameState& state, const Assets& assets) {
    (void)state; (void)assets;
    // TODO(tower): draw sprite "tower_<id>" with assets.DrawSprite, else a coloured shape.
}
