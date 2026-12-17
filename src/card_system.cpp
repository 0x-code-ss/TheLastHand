#include "card_system.hpp"

void OfferCards(GameState &state, const std::string &pool, int count) {
  (void)state;
  (void)pool;
  (void)count;
  // TODO(card): see card_system.hpp.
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
