#include "card_system.hpp"

#include <random>
#include <vector>

namespace {

bool IsEffectUsable(const GameState &state, const Effect &effect) {
  switch (effect.type) {
    case EffectType::CoinMult:
      return true;

    case EffectType::Buff:
      for (const Slot &slot : state.slots) {
        if (!slot.tower || !slot.tower->def) continue;
        if (effect.target == "all" || slot.tower->def->id == effect.target) {
          return true;
        }
      }
      return false;

    case EffectType::LevelUp:
      for (const Slot &slot : state.slots) {
        if (!slot.tower || !slot.tower->def) continue;
        if ((effect.target == "any" || slot.tower->def->id == effect.target) &&
            slot.tower->level < kTowerLevels) {
          return true;
        }
      }
      return false;

    case EffectType::Merge:
      for (size_t i = 0; i < state.slots.size(); ++i) {
        if (!state.slots[i].tower || !state.slots[i].tower->def) continue;
        const Tower &a = *state.slots[i].tower;
        if (a.level >= kTowerLevels) continue;
        if (effect.target != "any" && a.def->id != effect.target) continue;

        for (size_t j = i + 1; j < state.slots.size(); ++j) {
          if (!state.slots[j].tower || !state.slots[j].tower->def) continue;
          const Tower &b = *state.slots[j].tower;
          if (b.def->id == a.def->id && b.level == a.level) {
            return true;
          }
        }
      }
      return false;

    case EffectType::ChangeTower:
      if (state.data.FindTower(effect.to) == nullptr) return false;
      for (const Slot &slot : state.slots) {
        if (!slot.tower || !slot.tower->def) continue;
        const std::string &id = slot.tower->def->id;
        if ((effect.target == "any" || id == effect.target) &&
            id != effect.to) {
          return true;
        }
      }
      return false;
  }
  return false;
}

bool IsCardUsable(const GameState &state, const CardDef &card) {
  if (card.pool == kPoolLevelEnd) {
    return true;
  }
  for (const Effect &effect : card.effects) {
    if (!IsEffectUsable(state, effect)) {
      return false;
    }
  }
  return true;
}

}  // namespace

void OfferCards(GameState &state, const std::string &pool, int count) {
  state.offered.clear();
  if (count <= 0) return;

  std::vector<const CardDef *> candidates;
  for (const CardDef *card : state.data.CardsInPool(pool)) {
    if (card->weight > 0 && IsCardUsable(state, *card)) {
      candidates.push_back(card);
    }
  }

  for (int drawn = 0; drawn < count && !candidates.empty(); ++drawn) {
    int totalWeight = 0;
    for (const CardDef *card : candidates) {
      totalWeight += card->weight;
    }
    if (totalWeight <= 0) break;

    std::uniform_int_distribution<int> dist(0, totalWeight - 1);
    int roll = dist(state.rng);

    size_t picked = 0;
    for (size_t i = 0; i < candidates.size(); ++i) {
      roll -= candidates[i]->weight;
      if (roll < 0) {
        picked = i;
        break;
      }
    }

    state.offered.push_back(candidates[picked]->id);
    candidates.erase(candidates.begin() + static_cast<std::ptrdiff_t>(picked));
  }
}

bool PickCard(GameState &state, int index) {
  (void)state;
  (void)index;
  // TODO(card): see card_system.hpp.
  return false;
}

bool ChooseTower(GameState &state, int slot) {
  (void)state;
  (void)slot;
  // TODO(card): see card_system.hpp.
  return false;
}

bool CanChooseTower(const GameState &state, int slot) {
  (void)state;
  (void)slot;
  // TODO(card): see card_system.hpp.
  return false;
}

void ApplyEffect(GameState &state, const Effect &effect) {
  (void)state;
  (void)effect;
  // TODO(card): see card_system.hpp.
}

bool ReplaceJoker(GameState &state, int jokerIndex) {
  (void)state;
  (void)jokerIndex;
  // TODO(card): see card_system.hpp.
  return false;
}

void RevertEffect(GameState &state, const Effect &effect) {
  (void)state;
  (void)effect;
  // TODO(card): see card_system.hpp.
}
