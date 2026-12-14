#include "tower_system.hpp"

#include <initializer_list>
#include <iostream>
#include <random>
#include <stdexcept>

namespace {
void Check(bool passed, const char* name) {
    if (!passed) throw std::runtime_error(name);
    std::cout << "[PASS] " << name << '\n';
}

GameData TestData(std::initializer_list<const char*> hybrids = {}) {
    GameData data;
    auto addTower = [&](const char* id) {
        TowerDef tower;
        tower.id = id;
        tower.levels.resize(kTowerLevels);
        data.towers.push_back(tower);
    };
    for (const char* id : {"archer", "frost", "cannon"}) addTower(id);
    for (const char* id : hybrids) addTower(id);

    LevelDef level;
    level.id = "test";
    level.path = {{0, 0}, {100, 0}};
    level.slots = {{{0, 80}, "archer"}, {{80, 80}, "archer"},
                   {{160, 80}, "frost"}, {{240, 80}, "cannon"}};
    data.levels.push_back(level);
    return data;
}

void TestChanges(const GameData& data, const RunDef& run) {
    GameState state(data, run, 42);
    state.slots[1].tower.reset();
    Tower& a = *state.slots[0].tower;
    a.bonus = {1.5f, 1.25f, 1.75f};
    a.cooldown = 2.0f;

    Check(!LevelUpTower(state, -1) && !LevelUpTower(state, 4) &&
          !LevelUpTower(state, 1), "Level up rejects invalid and empty slots");
    Check(LevelUpTower(state, 0) && a.level == 2 && a.cooldown == 2.0f &&
          a.bonus.damage == 1.5f, "Level up adds one level and preserves tower state");
    Check(LevelUpTower(state, 0) && !LevelUpTower(state, 0) &&
          a.level == kTowerLevels, "Level up stops at the maximum");

    Check(!ChangeTowerType(state, -1, "frost") && !ChangeTowerType(state, 4, "frost") &&
          !ChangeTowerType(state, 1, "frost"), "Type change rejects invalid and empty slots");
    Check(!ChangeTowerType(state, 0, "missing") && !ChangeTowerType(state, 0, "archer") &&
          a.def == data.FindTower("archer") && a.cooldown == 2.0f,
          "Unknown and unchanged types leave the tower alone");
    Check(ChangeTowerType(state, 0, "frost") && a.def == data.FindTower("frost") &&
          a.level == kTowerLevels && a.bonus.damage == 1.5f && a.bonus.range == 1.25f &&
          a.bonus.fireRate == 1.75f && a.cooldown == 0.0f,
          "Type change keeps level and bonuses and resets cooldown");
}

void TestRejections(const GameData& data, const RunDef& run, const Effect& merge) {
    GameState state(data, run, 42);
    const auto rng = state.rng;
    auto rejected = [&](int a, int b) {
        return !CanMerge(state, a, b) && !MergeTowers(state, a, b, merge);
    };
    Check(rejected(-1, 0) && rejected(0, 4) && rejected(0, 0),
          "Merge rejects invalid or repeated slots");
    Check(rejected(0, 3), "Unrelated types cannot merge");
    Check(rejected(0, 2), "Fusion requires a registered result type");
    state.slots[2].tower.reset();
    Check(rejected(2, 0) && rejected(0, 2), "Either empty slot prevents merging");
    state.slots[1].tower->level = 2;
    Check(rejected(0, 1), "Different levels cannot merge");
    state.slots[0].tower->level = state.slots[1].tower->level = kTowerLevels;
    Check(rejected(0, 1), "Maximum-level towers cannot merge");
    Check(state.slots[0].tower && state.slots[1].tower &&
          state.slots[0].tower->level == kTowerLevels &&
          state.slots[1].tower->level == kTowerLevels &&
          state.slots[0].tower->bonus.damage == 1.0f && state.rng == rng,
          "Rejected merges preserve towers and random state");
}

void TestBonuses(const GameData& data, const RunDef& run, Effect merge) {
    GameState state(data, run, 42);
    merge.bonusChance = 0.0f;
    Tower& a = *state.slots[0].tower;
    a.cooldown = 0.5f;
    Check(CanMerge(state, 0, 1) && MergeTowers(state, 0, 1, merge) &&
          a.level == 2 && !state.slots[1].tower && a.bonus.damage == 1.0f &&
          a.def == data.FindTower("archer") && a.cooldown == 0.5f,
          "Chance 0 upgrades A and clears B without a bonus");

    merge.bonusChance = 1.0f;
    auto checkBonus = [&](BuffStat stat, StatMods expected, const char* name) {
        GameState pair(data, run, 42);
        merge.bonusStat = stat;
        const StatMods& bonus = pair.slots[0].tower->bonus;
        Check(MergeTowers(pair, 0, 1, merge) && bonus.damage == expected.damage &&
              bonus.range == expected.range && bonus.fireRate == expected.fireRate, name);
    };
    checkBonus(BuffStat::Damage,   {1.5f, 1.0f, 1.0f}, "Chance 1 boosts only damage");
    checkBonus(BuffStat::Range,    {1.0f, 1.5f, 1.0f}, "Chance 1 boosts only range");
    checkBonus(BuffStat::FireRate, {1.0f, 1.0f, 1.5f}, "Chance 1 boosts only fire rate");

    GameState stacked(data, run, 42);
    merge.bonusStat = BuffStat::Damage;
    const Tower& first = *stacked.slots[0].tower;
    Check(MergeTowers(stacked, 0, 1, merge) && EffectiveStats(stacked, first).damage == 1.5f,
          "The permanent bonus affects the tower's damage");
    stacked.slots[1].tower = first;
    Check(MergeTowers(stacked, 0, 1, merge) && first.level == kTowerLevels &&
          first.bonus.damage == kMaxMergeBonus, "Stacked bonuses stop at 2x");

    GameState randomPair(data, run, 123);
    auto expected = randomPair.rng;
    merge.bonusChance = 0.5f;
    const bool lucky = std::bernoulli_distribution(merge.bonusChance)(expected);
    Check(MergeTowers(randomPair, 0, 1, merge) && randomPair.rng == expected &&
          randomPair.slots[0].tower->bonus.damage == (lucky ? 1.5f : 1.0f),
          "A seeded roll determines the bonus");
}

void TestFusion(const RunDef& run, const Effect& merge) {
    const GameData data = TestData({"frost_archer", "cannon_frost"});
    for (int a : {0, 2}) {
        GameState state(data, run, 42);
        const int b = a == 0 ? 2 : 0;
        Tower& first = *state.slots[a].tower;
        first.bonus.damage = 1.25f;
        first.cooldown = 1.0f;
        Check(CanMerge(state, a, b) && MergeTowers(state, a, b, merge) &&
              first.def == data.FindTower("frost_archer") && first.level == 2 &&
              first.bonus.damage == 1.875f && first.cooldown == 0.0f && !state.slots[b].tower,
              a == 0 ? "Archer + Frost creates Frost Archer" : "Frost + Archer creates Frost Archer");
    }
    GameState other(data, run, 42);
    Check(CanMerge(other, 2, 3) && CanMerge(other, 3, 2) &&
          MergeTowers(other, 2, 3, merge) && !other.slots[3].tower &&
          other.slots[2].tower->def == data.FindTower("cannon_frost"),
          "A second registered pair works without special rules");
    const GameData ambiguous = TestData({"cannon_archer", "archer_cannon"});
    GameState conflict(ambiguous, run, 42);
    Check(!CanMerge(conflict, 0, 3) && !CanMerge(conflict, 3, 0) &&
          !MergeTowers(conflict, 0, 3, merge) && conflict.slots[0].tower && conflict.slots[3].tower,
          "Conflicting result types leave both towers in place");
    GameState state(data, run, 42);
    state.slots[0].tower->level = 2;
    Check(!CanMerge(state, 0, 2) && !MergeTowers(state, 0, 2, merge), "Fusion requires equal levels");
    state.slots[0].tower->level = state.slots[2].tower->level = kTowerLevels;
    Check(!CanMerge(state, 0, 2) && !MergeTowers(state, 0, 2, merge), "Fusion respects the level cap");
}
}  // namespace

int main() {
    RunDef run;
    run.levels = {"test"};
    const GameData data = TestData();
    Effect merge;
    merge.type = EffectType::Merge;
    merge.bonusChance = 1.0f;
    merge.bonusValue = 1.5f;

    try {
        TestChanges(data, run);
        TestRejections(data, run, merge);
        TestBonuses(data, run, merge);
        TestFusion(run, merge);
    } catch (const std::exception& error) {
        std::cerr << "[FAIL] " << error.what() << '\n';
        return 1;
    }
    std::cout << "All tower checks passed.\n";
}
