#include "enemy.hpp"
#include <algorithm>
#include <cmath>

#include <algorithm>
#include <cmath>

Enemy::Enemy(const EnemyDef& def, const Path& path)
    : def_(&def), path_(&path), pos_(path.Points().front()),
      hp_(static_cast<float>(def.hp)) {}


void Enemy::Update(float dt) {
    if (reachedEnd_ || dt <= 0.0f) return;

    const auto& points = path_->Points();

    // Move towards the next waypoint, handling multiple waypoints if needed.
    auto walk = [&](float distance) {
        while (distance > 0.0f && nextPoint_ < points.size()) {
            const Vector2 target = points[nextPoint_];

            const float dx = target.x - pos_.x;
            const float dy = target.y - pos_.y;
            const float length = std::sqrt(dx * dx + dy * dy);

            // If we can reach the waypoint, move to it and continue.
            if (length <= distance) {
                pos_ = target;
                travelled_ += length;
                distance -= length;
                ++nextPoint_;
            } else {
                // Otherwise, move only the remaining distance towards it.
                const float ratio = distance / length;
                pos_.x += dx * ratio;
                pos_.y += dy * ratio;
                travelled_ += distance;
                distance = 0.0f;
            }
        }

        // Mark the enemy as escaped once it reaches the final waypoint.
        if (nextPoint_ >= points.size()) {
            pos_ = points.back();
            reachedEnd_ = true;
        }
    };

    float slowDuration = 0.0f;

    if (slowTimeLeft_ > 0.0f) {
        // Apply the slow only for the time it is still active.
        slowDuration = std::min(dt, slowTimeLeft_);

        walk(def_->speed * (1.0f - slowFactor_) * slowDuration);

        slowTimeLeft_ -= slowDuration;

        // Reset the slow once its duration runs out.
        if (slowTimeLeft_ <= 0.0f) {
            slowTimeLeft_ = 0.0f;
            slowFactor_ = 0.0f;
        }
    }

    // Use normal movement for the rest of the frame after the slow expires.
    if (!reachedEnd_ && dt > slowDuration) {
        walk(def_->speed * (dt - slowDuration));
    }
}

void Enemy::TakeDamage(float amount, const std::string& damageType) {
    if (amount <= 0.0f) return;

    // Use the resistance for this damage type, if one is defined.
    float resist = 0.0f;
    const auto it = def_->resist.find(damageType);

    if (it != def_->resist.end()) {
        resist = it->second;
    }

    // Calculate the damage after resistance and armor, with a minimum damage.
    const float damage = std::max(
        kMinDamageDealt,
        amount * (1.0f - resist) - def_->armor
    );

    hp_ -= damage;
}

void Enemy::ApplySlow(float factor, float duration) {
    if (factor <= 0.0f || duration <= 0.0f) return;

    // A stronger slow replaces the current one; a weaker slow is ignored.
    if (slowTimeLeft_ <= 0.0f || factor >= slowFactor_) {
        slowFactor_ = factor;
        slowTimeLeft_ = duration;
    }
}

void Enemy::Draw(const Assets& assets) const {
    if (assets.DrawSprite("enemy_" + def_->id, pos_, def_->radius * 2.0f)) return;

    // Draw a circle if no enemy sprite is available.
    Color c{
        (unsigned char)def_->color[0],
        (unsigned char)def_->color[1],
        (unsigned char)def_->color[2],
        255
    };

    DrawCircleV(pos_, def_->radius, c);
}
