#include "card_system.hpp"
#include "game_data.hpp"
#include "game_state.hpp"

#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>

static GameData LoadValidData() {
  std::vector<std::string> errors;
  GameData data = LoadGameData("data", errors);
  assert(errors.empty());
  return data;
}

void TestSameSeedSameOffer() {
  GameData data = LoadValidData();
  const RunDef *run = data.FindRun("default");
  assert(run != nullptr);

  GameState a(data, *run, 42);
  GameState b(data, *run, 42);

  OfferCards(a, kPoolWave, 3);
  OfferCards(b, kPoolWave, 3);
  assert(!a.offered.empty());
  assert(a.offered == b.offered);

  OfferCards(a, kPoolLevelEnd, 3);
  OfferCards(b, kPoolLevelEnd, 3);
  assert(!a.offered.empty());
  assert(a.offered == b.offered);
}

void TestThousandDraws() {
  GameData data = LoadValidData();
  const RunDef *run = data.FindRun("default");
  assert(run != nullptr);
  const TowerDef *cannon = data.FindTower("cannon");
  assert(cannon != nullptr);

  GameState state(data, *run, 1337);

  // Leave exactly one max-level cannon tower so level_up, merge,
  // archer-only buffs, and change_tower->cannon are all unusable.
  for (Slot &slot : state.slots) {
    slot.tower.reset();
  }
  assert(!state.slots.empty());
  Tower maxedCannon;
  maxedCannon.def = cannon;
  maxedCannon.level = kTowerLevels;
  state.slots[0].tower = maxedCannon;

  const std::set<std::string> unusable = {
      "drill_any", "merge_basic", "merge_lucky", "eagle_eye",
      "quick_hands", "sharpened_arrows", "to_cannon",
  };

  for (int i = 0; i < 1000; ++i) {
    OfferCards(state, kPoolWave, 3);
    assert(!state.offered.empty());
    assert(state.offered.size() <= 3);

    std::set<std::string> seen;
    for (const std::string &id : state.offered) {
      assert(seen.insert(id).second);  // no repeats in one offer
      const CardDef *card = data.FindCard(id);
      assert(card != nullptr);
      assert(card->pool == kPoolWave);          // right pool
      assert(unusable.find(id) == unusable.end());  // usable only
    }
  }

  // With no towers on the board, no wave card in data/cards is usable.
  state.slots[0].tower.reset();
  OfferCards(state, kPoolWave, 3);
  assert(state.offered.empty());
}

void TestJokersWhenFull() {
  GameData data = LoadValidData();
  const RunDef *run = data.FindRun("default");
  assert(run != nullptr);

  GameState state(data, *run, 999);
  for (Slot &slot : state.slots) {
    slot.tower.reset();
  }

  std::vector<const CardDef *> allJokers = data.CardsInPool(kPoolLevelEnd);
  assert(!allJokers.empty());

  state.jokers.clear();
  for (int i = 0; i < kMaxJokers; ++i) {
    state.jokers.push_back(allJokers[i % allJokers.size()]->id);
  }
  assert(static_cast<int>(state.jokers.size()) == kMaxJokers);

  std::set<std::string> held(state.jokers.begin(), state.jokers.end());
  bool sawHeldCopy = false;

  for (int i = 0; i < 1000; ++i) {
    OfferCards(state, kPoolLevelEnd, 3);
    assert(!state.offered.empty());
    assert(state.offered.size() <= 3);

    std::set<std::string> seen;
    for (const std::string &id : state.offered) {
      assert(seen.insert(id).second);
      const CardDef *card = data.FindCard(id);
      assert(card != nullptr);
      assert(card->pool == kPoolLevelEnd);
      if (held.count(id)) {
        sawHeldCopy = true;
      }
    }
  }

  assert(sawHeldCopy);
}

void TestHybridMergeUsable() {
  GameData data = LoadValidData();
  const RunDef *run = data.FindRun("default");
  assert(run != nullptr);

  // Register a hybrid tower (frost_archer) so frost + archer can merge via CanMerge.
  if (data.FindTower("frost_archer") == nullptr) {
    TowerDef hybrid = *data.FindTower("archer");
    hybrid.id = "frost_archer";
    hybrid.name = "Frost Archer";
    data.towers.push_back(hybrid);
  }

  const TowerDef *frost = data.FindTower("frost");
  const TowerDef *archer = data.FindTower("archer");
  assert(frost != nullptr && archer != nullptr);

  GameState state(data, *run, 77);
  for (Slot &slot : state.slots) {
    slot.tower.reset();
  }
  assert(state.slots.size() >= 2);

  Tower t1;
  t1.def = frost;
  t1.level = 1;
  state.slots[0].tower = t1;

  Tower t2;
  t2.def = archer;
  t2.level = 1;
  state.slots[1].tower = t2;

  bool sawMerge = false;
  for (int i = 0; i < 200; ++i) {
    OfferCards(state, kPoolWave, 3);
    for (const std::string &id : state.offered) {
      if (id == "merge_basic" || id == "merge_lucky") {
        sawMerge = true;
      }
    }
  }
  assert(sawMerge);
}

int main() {
  TestSameSeedSameOffer();
  TestThousandDraws();
  TestJokersWhenFull();
  TestHybridMergeUsable();
  std::cout << "card_system_test: all checks passed\n";
  return 0;
}
