#include "card.hpp"

#include "common.hpp"
#include "json_util.hpp"

using json = nlohmann::json;

static EffectType ParseType(const std::string& s, const std::string& file) {
    if (s == "buff") return EffectType::Buff;
    if (s == "level_up") return EffectType::LevelUp;
    if (s == "merge") return EffectType::Merge;
    if (s == "change_tower") return EffectType::ChangeTower;
    if (s == "coin_mult") return EffectType::CoinMult;
    throw std::runtime_error(file + ": unknown effect type '" + s +
                             "' (use buff, level_up, merge, change_tower or coin_mult)");
}

static BuffStat ParseStat(const std::string& s, const std::string& file) {
    if (s == "damage") return BuffStat::Damage;
    if (s == "range") return BuffStat::Range;
    if (s == "fire_rate") return BuffStat::FireRate;
    throw std::runtime_error(file + ": unknown stat '" + s + "' (use damage, range or fire_rate)");
}

CardDef LoadCardFile(const std::string& file) {
    json j = ReadJsonFile(file);
    CardDef d;
    d.file = file;
    d.id = Require<std::string>(j, "id", file);
    d.name = GetOr<std::string>(j, "name", d.id, file);
    d.description = GetOr<std::string>(j, "description", "", file);
    d.author = GetOr<std::string>(j, "author", "unknown", file);
    d.pool = GetOr<std::string>(j, "pool", d.pool, file);
    d.weight = GetOr<int>(j, "weight", 1, file);

    if (!j.contains("effects") || !j["effects"].is_array())
        throw std::runtime_error(file + ": missing required field 'effects' (a list)");
    for (const auto& e : j["effects"]) {
        Effect fx;
        fx.type = ParseType(Require<std::string>(e, "type", file), file);
        switch (fx.type) {
        case EffectType::Buff:
            fx.target = Require<std::string>(e, "target", file);
            fx.stat = ParseStat(Require<std::string>(e, "stat", file), file);
            fx.value = Require<float>(e, "value", file);
            break;
        case EffectType::LevelUp:
            fx.target = Require<std::string>(e, "target", file);
            break;
        case EffectType::Merge:
            fx.target = Require<std::string>(e, "target", file);
            fx.bonusChance = Require<float>(e, "bonus_chance", file);
            fx.bonusStat = ParseStat(Require<std::string>(e, "bonus_stat", file), file);
            fx.bonusValue = Require<float>(e, "bonus_value", file);
            break;
        case EffectType::ChangeTower:
            fx.target = Require<std::string>(e, "target", file);
            fx.to = Require<std::string>(e, "to", file);
            break;
        case EffectType::CoinMult:
            fx.value = Require<float>(e, "value", file);
            break;
        }
        d.effects.push_back(fx);
    }
    return d;
}

std::vector<CardDef> LoadAllCards(const std::string& dir, std::vector<std::string>& errors) {
    return LoadAllFrom<CardDef>(dir, errors, LoadCardFile);
}

static void ValidateOne(const CardDef& d, std::vector<std::string>& err) {
    auto add = [&](const std::string& msg) { err.push_back(d.file + ": " + msg); };

    if (!IsValidId(d.id))
        add("id must be 1-32 characters using only a-z, 0-9, '_' and '-' (got '" + d.id + "')");
    if (d.name.empty()) add("name must not be empty");
    if (d.weight < 1 || d.weight > kMaxCardWeight)
        add("weight must be 1-" + std::to_string(kMaxCardWeight));
    if (d.effects.empty() || d.effects.size() > static_cast<size_t>(kMaxCardEffects))
        add("needs 1-" + std::to_string(kMaxCardEffects) + " effects (has " +
            std::to_string(d.effects.size()) + ")");
    if (d.pool != kPoolWave && d.pool != kPoolLevelEnd)
        add(std::string("pool must be \"") + kPoolWave + "\" or \"" + kPoolLevelEnd + "\"");
    for (size_t i = 0; i < d.effects.size(); ++i) {
        const Effect& e = d.effects[i];
        std::string where = "effect " + std::to_string(i + 1) + ": ";
        if (e.type != EffectType::CoinMult && e.target.empty()) add(where + "target must not be empty");
        if (e.type != EffectType::Buff && e.target == "all")
            add(where + "only buff effects may target \"all\" (use \"any\")");
        if (e.type == EffectType::Buff && e.target == "any")
            add(where + "a buff targets a tower id or \"all\", not \"any\"");
        if ((e.type == EffectType::Buff || e.type == EffectType::CoinMult) &&
            (e.value < kMinBuffValue || e.value > kMaxBuffValue))
            add(where + "value must be 0.1-5 (1.25 means +25%)");
        if (e.type == EffectType::Merge) {
            if (e.bonusChance < 0.0f || e.bonusChance > 1.0f) add(where + "bonus_chance must be 0-1");
            if (e.bonusValue < kMinBuffValue || e.bonusValue > kMaxBuffValue)
                add(where + "bonus_value must be 0.1-5");
        }
        if (e.type == EffectType::ChangeTower && !IsValidId(e.to))
            add(where + "'to' must be a tower id");
    }
}

std::vector<std::string> ValidateCards(const std::vector<CardDef>& defs,
                                       std::vector<CardDef>* valid) {
    return ValidateSet(defs, "card", ValidateOne, valid);
}
