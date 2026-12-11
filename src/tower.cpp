#include "tower.hpp"

#include "common.hpp"
#include "json_util.hpp"

using json = nlohmann::json;

TowerDef LoadTowerFile(const std::string& file) {
    json j = ReadJsonFile(file);
    TowerDef d;
    d.file = file;
    d.id = Require<std::string>(j, "id", file);
    d.name = GetOr<std::string>(j, "name", d.id, file);
    d.author = GetOr<std::string>(j, "author", "unknown", file);
    d.damageType = GetOr<std::string>(j, "damage_type", d.damageType, file);
    d.projectileSpeed = GetOr<float>(j, "projectile_speed", d.projectileSpeed, file);
    ReadColor(j, d.color, file);

    if (!j.contains("levels") || !j["levels"].is_array())
        throw std::runtime_error(file + ": missing required field 'levels' (a list)");
    for (const auto& l : j["levels"]) {
        TowerLevelStats s;
        s.damage = Require<float>(l, "damage", file);
        s.range = Require<float>(l, "range", file);
        s.fireRate = Require<float>(l, "fire_rate", file);
        s.splashRadius = GetOr<float>(l, "splash_radius", 0.0f, file);
        s.slowFactor = GetOr<float>(l, "slow_factor", 0.0f, file);
        s.slowDuration = GetOr<float>(l, "slow_duration", 0.0f, file);
        d.levels.push_back(s);
    }
    return d;
}

std::vector<TowerDef> LoadAllTowers(const std::string& dir, std::vector<std::string>& errors) {
    return LoadAllFrom<TowerDef>(dir, errors, LoadTowerFile);
}

static void ValidateOne(const TowerDef& d, std::vector<std::string>& err) {
    auto add = [&](const std::string& msg) { err.push_back(d.file + ": " + msg); };

    if (!IsValidId(d.id))
        add("id must be 1-32 characters using only a-z, 0-9, '_' and '-' (got '" + d.id + "')");
    for (int i = 0; i < 3; ++i)
        if (d.color[i] < 0 || d.color[i] > 255) { add("color values must be 0-255"); break; }
    if (!IsValidId(d.damageType)) add("damage_type must be a valid id (got '" + d.damageType + "')");
    if (d.projectileSpeed < 0 || d.projectileSpeed > kMaxProjectileSpeed)
        add("projectile_speed must be 0-" + std::to_string(static_cast<int>(kMaxProjectileSpeed)));
    if (d.levels.size() != static_cast<size_t>(kTowerLevels)) {
        add("needs exactly " + std::to_string(kTowerLevels) + " levels (has " +
            std::to_string(d.levels.size()) + ")");
        return;
    }
    for (size_t i = 0; i < d.levels.size(); ++i) {
        const auto& s = d.levels[i];
        std::string lv = "level " + std::to_string(i + 1) + ": ";
        if (s.damage <= 0 || s.damage > kMaxTowerDamage)
            add(lv + "damage must be above 0 and at most " + std::to_string(static_cast<int>(kMaxTowerDamage)));
        if (s.range < kMinTowerRange || s.range > kMaxTowerRange)
            add(lv + "range must be " + std::to_string(static_cast<int>(kMinTowerRange)) + "-" +
                std::to_string(static_cast<int>(kMaxTowerRange)));
        if (s.fireRate < kMinTowerFireRate || s.fireRate > kMaxTowerFireRate)
            add(lv + "fire_rate must be 0.1-20");
        if (s.splashRadius < 0 || s.splashRadius > kMaxTowerSplash)
            add(lv + "splash_radius must be 0-" + std::to_string(static_cast<int>(kMaxTowerSplash)));
        if (s.slowFactor < 0 || s.slowFactor > kMaxTowerSlowFactor)
            add(lv + "slow_factor must be 0-0.9");
        if (s.slowDuration < 0 || s.slowDuration > kMaxTowerSlowDuration)
            add(lv + "slow_duration must be 0-10");
        if (s.slowFactor > 0 && s.slowDuration <= 0)
            add(lv + "slow_factor needs a slow_duration above 0");
    }
}

std::vector<std::string> ValidateTowers(const std::vector<TowerDef>& defs,
                                        std::vector<TowerDef>* valid) {
    return ValidateSet(defs, "tower", ValidateOne, valid);
}
