#include "data.hpp"

#include <fstream>
#include <set>
#include <stdexcept>
#include <nlohmann/json.hpp>

#include "common.hpp"

using json = nlohmann::json;

EnemyDef LoadEnemyFile(const std::string& file) {
    std::ifstream f(file);
    if (!f) throw std::runtime_error(file + ": cannot open file");

    try {
        json j = json::parse(f);
        EnemyDef d;
        d.file = file;
        d.id = j.at("id").get<std::string>();
        d.name = j.value("name", d.id);
        d.author = j.value("author", std::string("unknown"));
        d.speed = j.value("speed", d.speed);   // value(): default if missing
        d.hp = j.value("hp", d.hp);
        if (j.contains("reward"))
            throw std::runtime_error(file + ": 'reward' was renamed to 'coins'");
        d.coins = j.value("coins", d.coins);
        d.armor = j.value("armor", d.armor);
        if (j.contains("resist")) {
            if (!j["resist"].is_object())
                throw std::runtime_error(file + ": resist must be an object like {\"fire\": 0.5}");
            for (auto it = j["resist"].begin(); it != j["resist"].end(); ++it) {
                if (!it.value().is_number())
                    throw std::runtime_error(file + ": resist '" + it.key() + "' must be a number");
                d.resist[it.key()] = it.value().get<float>();
            }
        }
        d.radius = j.value("radius", d.radius);

        if (j.contains("color")) {
            const auto& c = j["color"];
            if (!c.is_array() || c.size() != 3)
                throw std::runtime_error(file + ": color must be [r, g, b]");
            for (int i = 0; i < 3; ++i) d.color[i] = c[i].get<int>();
        }
        return d;
    } catch (const json::exception& e) {
        throw std::runtime_error(file + ": " + e.what());
    }
}

std::vector<EnemyDef> LoadAllEnemies(const std::string& dir,
                                     std::vector<std::string>& errors) {
    std::vector<EnemyDef> out;
    for (const auto& file : ListJsonFiles(dir, errors)) {
        try {
            out.push_back(LoadEnemyFile(file));
        } catch (const std::exception& e) {
            errors.push_back(e.what());
        }
    }
    return out;
}

static void ValidateOne(const EnemyDef& d, std::vector<std::string>& err) {
    auto add = [&](const std::string& msg) { err.push_back(d.file + ": " + msg); };

    if (!IsValidId(d.id))
        add("id must be 1-32 characters using only a-z, 0-9, '_' and '-' (got '" + d.id + "')");
    if (d.speed < kMinEnemySpeed || d.speed > kMaxEnemySpeed)
        add("speed must be " + std::to_string(static_cast<int>(kMinEnemySpeed)) + "-" +
            std::to_string(static_cast<int>(kMaxEnemySpeed)));
    if (d.hp < kMinEnemyHp || d.hp > kMaxEnemyHp)
        add("hp must be " + std::to_string(kMinEnemyHp) + "-" + std::to_string(kMaxEnemyHp));
    if (d.coins < 0 || d.coins > kMaxEnemyCoins)
        add("coins must be 0-" + std::to_string(kMaxEnemyCoins));
    if (d.armor < 0 || d.armor > kMaxEnemyArmor)
        add("armor must be 0-" + std::to_string(static_cast<int>(kMaxEnemyArmor)));
    for (const auto& [type, v] : d.resist)
        if (v < kMinResist || v > kMaxResist)
            add("resist '" + type + "' must be -1 to 0.9 (0.5 = takes half damage)");
    if (d.radius < kMinEnemyRadius || d.radius > kMaxEnemyRadius)
        add("radius must be " + std::to_string(static_cast<int>(kMinEnemyRadius)) + "-" +
            std::to_string(static_cast<int>(kMaxEnemyRadius)));
    for (int i = 0; i < 3; ++i)
        if (d.color[i] < 0 || d.color[i] > 255) { add("color values must be 0-255"); break; }
}

std::vector<std::string> ValidateEnemies(const std::vector<EnemyDef>& defs,
                                         std::vector<EnemyDef>* valid) {
    std::vector<std::string> err;
    std::set<std::string> seen;
    if (valid) valid->clear();

    for (const auto& d : defs) {
        size_t before = err.size();
        ValidateOne(d, err);
        if (!seen.insert(d.id).second)
            err.push_back(d.file + ": id '" + d.id + "' is already used by another enemy");
        if (valid && err.size() == before) valid->push_back(d);
    }
    return err;
}

const EnemyDef& FindEnemy(const std::vector<EnemyDef>& defs, const std::string& id) {
    for (const auto& d : defs)
        if (d.id == id) return d;
    throw std::runtime_error("Unknown enemy id: " + id);
}
