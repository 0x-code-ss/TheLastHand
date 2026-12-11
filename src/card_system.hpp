#pragma once
#include "game_state.hpp"

// CONTRACT: card logic. Owner: Card track. Implement in card_system.cpp.
// Effect kinds and their JSON are in examples/ (card_*.json) and src/card.hpp.

// Replaces state.offered with up to `count` DIFFERENT card ids of pool `pool` (kPoolWave or
// kPoolLevelEnd), drawn with state.rng (never std::rand), weighted by CardDef::weight, without
// replacement. Only usable cards are drawn (fewer than `count` if need be, possibly none):
//   level_up     a matching tower with level < kTowerLevels exists
//   merge        two towers of a matching type and equal level < kTowerLevels exist
//   change_tower a tower of the `target` type exists (and `to` is a different tower type)
//   buff         a matching tower exists ("all" = any tower)
//   coin_mult    always usable
// Jokers (pool level_end): a joker already in state.jokers may be offered again; a new one only if
// state.jokers.size() < kMaxJokers.
// A card is usable when all its effects are. The same seed and state must give the same offer.
void OfferCards(GameState& state, const std::string& pool, int count);

// Command (UI): the player picks state.offered[index]. Valid only in WaveReward or LevelReward,
// with pending inactive and a valid index. Applies the instant effects (ApplyEffect) in order. If
// an effect needs the player to choose towers (level_up: 1, change_tower: 1, merge: 2), it stops
// there and sets state.pending; the rest of the card continues after ChooseTower. When nothing is
// pending: FinishReward(state). There is no skip, reroll or cancel.
// Jokers (pool level_end): if the card is already in state.jokers it does nothing at all (no second
// effect, no new slot); otherwise apply it and add its id to state.jokers (kMaxJokers at most).
// Returns false and changes nothing if the move is not allowed.
bool PickCard(GameState& state, int index);

// Command (UI): supplies a tower for state.pending. Valid only when pending is active and
// CanChooseTower is true. Adds the slot; when the effect has all its towers, applies it
// (LevelUpTower / MergeTowers / ChangeTowerType in tower_system.hpp) and continues with the
// card's remaining effects. Returns false and changes nothing if not allowed.
bool ChooseTower(GameState& state, int slot);

// True if `slot` is an acceptable next choice for state.pending (right tower type, can still be
// levelled, forms a valid merge pair with an already chosen tower...). The UI uses it to highlight.
bool CanChooseTower(const GameState& state, int slot);

// Applies one instant effect (no phase checks):
//   buff        multiply the stat by effect.value: target "all" -> globalMods, otherwise
//               typeMods[target]. Buffs stack by multiplying.
//   coin_mult   state.coinMult *= effect.value
// level_up, merge and change_tower are not instant (they need towers): see ChooseTower.
void ApplyEffect(GameState& state, const Effect& effect);
