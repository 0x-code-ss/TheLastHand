#include "enemy.hpp"

// ENEMY TRACK. Milestone 0 gives you the constructor and Draw. Everything else is yours.
// Try it with:  ./build/the_last_hand --preview meadow   (the enemy should walk the path)

Enemy::Enemy(const EnemyDef& def, const Path& path)
    : def_(&def), path_(&path), pos_(path.Points().front()), hp_(static_cast<float>(def.hp)) {}

void Enemy::Update(float dt) {
    (void)dt;
    // TODO(enemy): walk along path_->Points(): move towards points[nextPoint_] at
    // def_->speed * (1 - slowFactor_) pixels per second, add to travelled_, and
    // set reachedEnd_ after the last point. Let a slow wear off over time.
}

void Enemy::TakeDamage(float amount, const std::string& damageType) {
    (void)amount; (void)damageType;
    // TODO(enemy): lower hp_ using armor and resist (formula in enemy.hpp).
}

void Enemy::ApplySlow(float factor, float duration) {
    (void)factor; (void)duration;
    // TODO(enemy): see the comment in enemy.hpp (a stronger slow replaces a weaker one).
}

void Enemy::Draw(const Assets& assets) const {
    if (assets.DrawSprite("enemy_" + def_->id, pos_, def_->radius * 2.0f)) return;
    Color c{(unsigned char)def_->color[0], (unsigned char)def_->color[1],
            (unsigned char)def_->color[2], 255};
    DrawCircleV(pos_, def_->radius, c);
}
