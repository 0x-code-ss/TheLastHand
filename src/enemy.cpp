#include "enemy.hpp"
#include <algorithm>
#include <cmath>

// ENEMY TRACK. Milestone 0 gives you the constructor and Draw. Everything else is yours.
// Try it with:  ./build/the_last_hand --preview meadow   (the enemy should walk the path)

Enemy::Enemy(const EnemyDef& def, const Path& path)
    : def_(&def), path_(&path), pos_(path.Points().front()), hp_(static_cast<float>(def.hp)) {}


void Enemy::Update(float dt) {
    if (reachedEnd_ || dt <= 0.0f) {
        return;
    }

    const auto& points = path_->Points();

    if (nextPoint_ >= points.size()) {
        reachedEnd_ = true;
        return;
    }

    float distanceToWalk =
        def_->speed * (1.0f - slowFactor_) * dt;

    slowTimeLeft_ -= dt;

    if (slowTimeLeft_ <= 0.0f) {
        slowTimeLeft_ = 0.0f;
        slowFactor_ = 0.0f;
    }

    distanceToWalk = std::max(0.0f, distanceToWalk);


    while (distanceToWalk > 0.0f && nextPoint_ < points.size()) {
        Vector2 target = points[nextPoint_];

        float dx = target.x - pos_.x;
        float dy = target.y - pos_.y;

        float distance = std::sqrt(dx * dx + dy * dy);

        if (distance <= 0.000001f) {
            pos_ = target;
            nextPoint_++;
            continue;
        }

        float step = std::min(distanceToWalk, distance);


        pos_.x += (dx / distance) * step;
        pos_.y += (dy / distance) * step;

        travelled_ += step;
        distanceToWalk -= step;

        if (step >= distance) {
            pos_ = target;
            nextPoint_++;

            if (nextPoint_ >= points.size()) {
                reachedEnd_ = true;
                return;
            }
        }
    }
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
