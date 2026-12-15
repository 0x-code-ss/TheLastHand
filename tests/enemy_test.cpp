#include "enemy.hpp"
#include "enemy_system.hpp"
#include "game_data.hpp"
#include "game_state.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

void TestDamage() {
    EnemyDef def;
    def.hp = 100;
    def.armor = 5;
    def.resist["fire"] = 0.5f;

    Path path({Vector2{0, 0}, Vector2{100, 0}});
    Enemy enemy(def, path);

    enemy.TakeDamage(20, "fire");
    assert(std::abs(enemy.Hp() - 95.0f) < 0.001f);

    enemy.TakeDamage(0, "fire");
    assert(std::abs(enemy.Hp() - 95.0f) < 0.001f);

    enemy.TakeDamage(10, "unknown");
    assert(std::abs(enemy.Hp() - 90.0f) < 0.001f);
}

void TestMovement() {
    EnemyDef def;
    def.speed = 100;

    Path path({Vector2{0, 0}, Vector2{100, 0}});
    Enemy enemy(def, path);

    enemy.Update(0.5f);

    assert(std::abs(enemy.Position().x - 50.0f) < 0.001f);
    assert(std::abs(enemy.DistanceTravelled() - 50.0f) < 0.001f);
    assert(!enemy.ReachedEnd());
}

void TestSlow() {
    EnemyDef def;
    def.speed = 100;

    Path path({Vector2{0, 0}, Vector2{200, 0}});
    Enemy enemy(def, path);

    enemy.ApplySlow(0.4f, 1.0f);
    enemy.ApplySlow(0.2f, 1.0f);

    enemy.Update(0.5f);

    assert(std::abs(enemy.Position().x - 30.0f) < 0.001f);
}

   
void TestEnemyReachesEnd() {
    EnemyDef def;
    def.speed = 100;

    Path path({Vector2{0, 0}, Vector2{50, 0}});
    Enemy enemy(def, path);

    enemy.Update(1.0f);

    assert(enemy.ReachedEnd());
    assert(std::abs(enemy.Position().x - 50.0f) < 0.001f);
    assert(std::abs(enemy.DistanceTravelled() - 50.0f) < 0.001f);
}

void TestStrongerSlowReplacesWeaker() {
    EnemyDef def;
    def.speed = 100;

    Path path({Vector2{0, 0}, Vector2{200, 0}});
    Enemy enemy(def, path);

    enemy.ApplySlow(0.2f, 0.5f);
    enemy.ApplySlow(0.4f, 1.0f);

    enemy.Update(0.5f);

    // The stronger 40% slow should be active.
    assert(std::abs(enemy.Position().x - 30.0f) < 0.001f);
}

void TestMinimumDamage() {
    EnemyDef def;
    def.hp = 100;
    def.armor = 100;

    Path path({Vector2{0, 0}, Vector2{100, 0}});
    Enemy enemy(def, path);

    enemy.TakeDamage(1.0f, "unknown");

    assert(std::abs(enemy.Hp() - 99.0f) < 0.001f);
}


void TestEnemyUpkeep() {
    std::vector<std::string> errors;
    GameData data = LoadGameData("data", errors);

    assert(errors.empty());

    const RunDef* run = data.FindRun("default");
    assert(run != nullptr);

    GameState state(data, *run, 123);

    state.phase = Phase::Wave;
    state.coinMult = 2.0f;
    state.path = Path({Vector2{0, 0}, Vector2{10, 0}});

    const int startingLives = state.lives;
    const int startingCoins = state.coins;

    EnemyDef deadDef;
    deadDef.hp = 10;
    deadDef.speed = 0;
    deadDef.coins = 7;

    EnemyDef escapedDef;
    escapedDef.hp = 10;
    escapedDef.speed = 100;
    escapedDef.coins = 50;

    EnemyDef survivorDef;
    survivorDef.hp = 10;
    survivorDef.speed = 0;
    survivorDef.coins = 3;

    state.enemies.emplace_back(deadDef, state.path);
    state.enemies.emplace_back(escapedDef, state.path);
    state.enemies.emplace_back(survivorDef, state.path);

    // Kill the first enemy without making it escape.
    state.enemies[0].TakeDamage(100, "physical");

    // Kill the second enemy; it will also reach the end of the path.
    state.enemies[1].TakeDamage(100, "physical");

    UpdateEnemies(state, 0.2f);

    // The dead enemy rewards 7 * 2 coins.
    assert(state.coins == startingCoins + 14);

    // The escaped enemy costs one life, even though it is dead.
    assert(state.lives == startingLives - 1);

    // Only the surviving enemy should remain.
    assert(state.enemies.size() == 1);
    assert(!state.enemies[0].IsDead());
    assert(!state.enemies[0].ReachedEnd());
}

int main() {
    TestDamage();
    TestMovement();
    TestSlow();
    TestEnemyReachesEnd();
    TestStrongerSlowReplacesWeaker();
    TestMinimumDamage();
    TestEnemyUpkeep();
}