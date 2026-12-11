#pragma once
#include <string>
#include <vector>
#include "card.hpp"
#include "damage_type.hpp"
#include "data.hpp"
#include "level.hpp"
#include "run.hpp"
#include "tower.hpp"
#include "wave.hpp"

// CONTRACT: the read-only registry of everything loaded from data/.
// Loaded once at startup, never modified during a run, so pointers into it
// (e.g. Tower::def) stay valid. No raylib needed, so it works in --validate.
struct GameData {
    std::vector<DamageTypeDef> damageTypes;
    std::vector<EnemyDef> enemies;
    std::vector<TowerDef> towers;
    std::vector<CardDef> cards;
    std::vector<WaveSet> waves;
    std::vector<LevelDef> levels;
    std::vector<RunDef> runs;

    const DamageTypeDef* FindDamageType(const std::string& id) const;
    const RunDef* FindRun(const std::string& id) const;
    const EnemyDef* FindEnemy(const std::string& id) const;
    const TowerDef* FindTower(const std::string& id) const;
    const CardDef* FindCard(const std::string& id) const;
    const WaveSet* FindWaveSet(const std::string& id) const;
    const LevelDef* FindLevel(const std::string& id) const;

    // Empty if a run can start. Otherwise says why not (nothing loaded for a required kind,
    // or an empty card pool, so there would be nothing to offer).
    // Cards of one pool: use CardsInPool().
    std::vector<const CardDef*> CardsInPool(const std::string& pool) const;
    std::string PlayableProblem() const;
};

// Loads data/damage_types, enemies, towers, cards, waves, levels and runs (subfolders
// included), validates every file, then checks references between them:
//   towers        -> damage type exists
//   enemies       -> every resist key is a damage type
//   card effects  -> tower ids exist (target and `to`)
//   wave groups   -> enemy ids exist
//   levels        -> wave set exists, and every slot's starting tower exists
//   runs          -> every level id exists
// Anything invalid is left out of the result and described in `errors`
// ("file: what is wrong"), so one bad contribution never breaks the game.
GameData LoadGameData(const std::string& dataDir, std::vector<std::string>& errors);
