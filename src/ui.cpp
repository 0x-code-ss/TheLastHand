#include "ui.hpp"

void HandleInput(GameState& state, UiState& ui) {
    (void)state; (void)ui;
    // TODO(ui): mouse and keys -> PickCard / ChooseTower (see ui.hpp).
}

void DrawUi(const GameState& state, const UiState& ui) {
    (void)ui;
    // TODO(ui): HUD, the offered cards, hints, hover info, win/lose overlay.
    DrawText(TextFormat("level %d/%d   wave %d/%d   lives %d   coins %d", state.levelIndex + 1,
                        (int)state.run.levels.size(), state.wave + 1, state.TotalWaves(),
                        state.lives, state.coins),
             10, 10, 20, RAYWHITE);
}
