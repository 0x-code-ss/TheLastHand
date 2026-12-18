#include "enemy_system.hpp"

#include <algorithm>
#include <cmath>

void UpdateEnemies(GameState& state, float dt) {
     if (state.phase != Phase::Wave) return;
    // Update the movement of all enemies first.
    for (Enemy& enemy : state.enemies) {
        enemy.Update(dt);
    }

    // Remove escaped or defeated enemies while processing their rewards.
    state.enemies.erase(
        std::remove_if(
            state.enemies.begin(),
            state.enemies.end(),
            [&state](const Enemy& enemy) {

                // An escaped enemy costs one life and gives no coins.
                if (enemy.ReachedEnd()) {
                    state.lives = std::max(0, state.lives - 1);
                    return true;
                }

                // Reward the player when an enemy is defeated.
                if (enemy.IsDead()) {
                    state.coins += static_cast<int>(
                        std::lround(enemy.Def().coins * state.coinMult)
                    );
                    return true;
                }

                // Keep enemies that are still alive and on the path.
                return false;
            }
        ),
        state.enemies.end()
    );
}