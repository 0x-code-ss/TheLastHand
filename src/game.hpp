#pragma once
#include "assets.hpp"
#include "game_state.hpp"

// CONTRACT: the game loop. Owner: Main game logic track. Implement in game.cpp.

// Sets up level `levelIndex` of the run: levelIndex, level, waves, path, lives = startLives (lives
// reset every level), wave = 0, empty enemies/offered/pending, and every slot holding the starting
// tower named in the level file (towers reset every level). Coins, jokers, buffs and coin_mult are NOT
// reset: they carry over. Then phase = Ready. (Already implemented: it is the map set-up.)
void StartLevel(GameState& state, int levelIndex);

// Command (UI): the player presses Start. Valid only in Phase::Ready: StartWave(state), which sets
// phase = Wave. Returns false and changes nothing otherwise.
bool PressStart(GameState& state);

// Advances the run by dt seconds (main.cpp passes at most 0.05). By phase:
//   Wave         UpdateSpawner, UpdateEnemies, UpdateTowers, then
//                  lives <= 0       -> phase = Lost
//                  WaveFinished()   -> ++wave; then OfferCards(state, kPoolWave, run.offerCount)
//                                      and phase = WaveReward, but if the last wave just ended:
//                                      OfferCards(state, kPoolLevelEnd, ...) and LevelReward.
//                                      If nothing could be offered, call FinishReward(state).
//   Ready / WaveReward / LevelReward / Won / Lost   nothing (rewards end through FinishReward)
void UpdateGame(GameState& state, float dt);

// Called by the card system when the picked card is completely resolved (instant effects applied
// and every pending tower choice made). Clears offered and pending, then:
//   WaveReward   -> phase = Ready (the next wave waits for PressStart)
//   LevelReward  -> StartLevel(state, levelIndex + 1), or phase = Won after the last level
void FinishReward(GameState& state);

// Draws the world: background, path, slots, towers, enemies. (Implemented; it calls DrawTowers
// and Enemy::Draw. HUD and card screens are UI/UX.)
void DrawGame(const GameState& state, const Assets& assets);
