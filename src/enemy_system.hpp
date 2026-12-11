#pragma once
#include "game_state.hpp"

// CONTRACT: enemy upkeep. Owner: Enemy track. Implement in enemy_system.cpp.

// During Phase::Wave, once per frame:
//   1. Update(dt) every enemy in state.enemies.
//   2. Remove every enemy that ReachedEnd(): each costs the player 1 life (lives never
//      goes below 0), whatever its type, even if its hp is also 0.
//   3. Remove every enemy that IsDead() (no life lost) and pay for the kill:
//      state.coins += lround(Def().coins * state.coinMult). Enemies that reach the end pay nothing.
// The remaining enemies keep their order (spawn order). It only changes state.enemies,
// state.lives and state.coins. Deciding "Lost" when lives reach 0 is the game loop's job (game.cpp).
void UpdateEnemies(GameState& state, float dt);
