#pragma once
#include "game_state.hpp"

// CONTRACT: wave spawning. Owner: Main game logic track. Implement in wave_system.cpp.

// Starts wave number state.wave: resets state.spawner (time = 0, `spawned` = one 0 per group
// in state.waves->waves[wave].groups) and sets phase = Wave. Does not touch state.enemies.
void StartWave(GameState& state);

// During Phase::Wave: advance spawner.time by dt and spawn every enemy that is due.
// In a group the n-th enemy (n = 0, 1, ...) is due at time delay + n * interval, so the first
// one appears at `delay`. Up to `count` enemies per group; several may be due in one frame.
// Groups are handled in order. New enemies are added to the end of state.enemies as
// Enemy(*state.data.FindEnemy(group.enemy), state.path). Update spawner.spawned as you go.
void UpdateSpawner(GameState& state, float dt);

// True when phase == Wave, every group of the current wave has spawned all `count` enemies,
// and state.enemies is empty.
bool WaveFinished(const GameState& state);
