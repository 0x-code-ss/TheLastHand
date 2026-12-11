#pragma once
#include "game_state.hpp"

// UI/UX track. The UI READS GameState and acts only through the commands PickCard and
// ChooseTower (card_system.hpp) and PressStart (game.hpp). It never writes to GameState itself. Anything the UI needs
// to remember (like the hovered tower) lives in UiState.

struct UiState {
    int hoverSlot = -1;   // tower point under the mouse, -1 = none
};

// Mouse and keyboard -> commands. Called once per frame before UpdateGame.
//   Ready                                        click the Start button   -> PressStart
//   WaveReward / LevelReward, nothing pending   click a card or press 1-3 -> PickCard
//   a card is pending                            click a tower point      -> ChooseTower
// Use CanChooseTower to know which towers are valid, EffectiveStats for numbers.
void HandleInput(GameState& state, UiState& ui);

// Draws on top of DrawGame(), reading GameState only: HUD (lives, wave, level, coins, jokers),
// the Start button, the offered cards, a hint while a card waits for towers, tower range and stats on hover,
// and a Won / Lost overlay.
void DrawUi(const GameState& state, const UiState& ui);
