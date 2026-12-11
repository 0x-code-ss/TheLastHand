#pragma once
#include <string>
#include "assets.hpp"
#include "data.hpp"
#include "path.hpp"
#include "raylib.h"

// CONTRACT: the enemy API that other tracks use. Owner: Enemy track.
//   Tower track calls:   Position(), Radius(), TakeDamage(), ApplySlow(),
//                        DistanceTravelled() (to pick "the enemy furthest along")
//   Game logic calls:    Update(), IsDead(), ReachedEnd()
// Enemy keeps pointers to its EnemyDef (in GameData) and to the Path (in
// GameState), so neither may move while enemies exist.
class Enemy {
public:
    Enemy(const EnemyDef& def, const Path& path);

    // Advances the enemy by dt seconds (dt is at most 0.05).
    //   * If reachedEnd, do nothing.
    //   * A running slow counts down by dt; at 0 it is over.
    //   * The enemy walks `speed * (1 - slowFactor) * dt` pixels along the path, towards
    //     the waypoint at nextPoint_. It may pass several waypoints in one call; it must
    //     not cut a corner. Add every pixel walked to travelled_ (DistanceTravelled()).
    //   * Arriving at the last waypoint sets reachedEnd_ and leaves it exactly on that point.
    void Update(float dt);
    // Draws assets sprite "enemy_<id>" if it exists, else a coloured circle. (Implemented.)
    void Draw(const Assets& assets) const;

    // --- read ---
    Vector2 Position() const { return pos_; }
    float Radius() const { return def_->radius; }
    float Hp() const { return hp_; }
    const EnemyDef& Def() const { return *def_; }
    float DistanceTravelled() const { return travelled_; }   // pixels walked along the path
    bool IsDead() const { return hp_ <= 0; }
    bool ReachedEnd() const { return reachedEnd_; }

    // --- change ---
    // One hit of `amount` damage of kind `damageType` (an id from data/damage_types).
    // Removes   max(kMinDamageDealt, amount * (1 - resist) - armor)   hp, where armor and
    // resist (for that type, 0 if none) come from Def(). amount <= 0 changes nothing.
    // hp may end below 0.
    void TakeDamage(float amount, const std::string& damageType);
    // Moves the enemy `factor` slower (0.4 = 40% slower) for `duration` seconds.
    //   * factor <= 0 or duration <= 0: ignored.
    //   * No slow running, or factor >= the running one: this slow replaces it and the
    //     timer restarts at `duration`.
    //   * A weaker slow while a stronger one is running: ignored.
    //   * Armor and resist do not affect slows.
    void ApplySlow(float factor, float duration);

private:
    const EnemyDef* def_;
    const Path* path_;
    Vector2 pos_;
    size_t nextPoint_ = 1;     // index of the waypoint we are walking towards
    float hp_;
    float travelled_ = 0.0f;
    float slowFactor_ = 0.0f;
    float slowTimeLeft_ = 0.0f;
    bool reachedEnd_ = false;
};
