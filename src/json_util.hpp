#pragma once
// Helpers for the data loaders. They turn nlohmann's technical errors into
// messages a contributor can act on ("file: 'hp' has the wrong type").
#include <fstream>
#include <stdexcept>
#include <string>
#include <nlohmann/json.hpp>

inline nlohmann::json ReadJsonFile(const std::string& file) {
    std::ifstream f(file);
    if (!f) throw std::runtime_error(file + ": cannot open file");
    try {
        return nlohmann::json::parse(f);
    } catch (const nlohmann::json::exception& e) {
        throw std::runtime_error(file + ": " + e.what());
    }
}

// Optional field: returns `def` if the key is missing.
template <class T>
T GetOr(const nlohmann::json& j, const char* key, T def, const std::string& file) {
    if (!j.is_object() || !j.contains(key)) return def;
    try {
        return j.at(key).get<T>();
    } catch (const nlohmann::json::exception&) {
        throw std::runtime_error(file + ": '" + key + "' has the wrong type");
    }
}

// Required field: throws if the key is missing.
template <class T>
T Require(const nlohmann::json& j, const char* key, const std::string& file) {
    if (!j.is_object() || !j.contains(key))
        throw std::runtime_error(file + ": missing required field '" + key + "'");
    return GetOr<T>(j, key, T{}, file);
}

// Reads "color": [r, g, b] into out[3] if present.
inline void ReadColor(const nlohmann::json& j, int out[3], const std::string& file) {
    if (!j.is_object() || !j.contains("color")) return;
    const auto& c = j["color"];
    if (!c.is_array() || c.size() != 3 || !c[0].is_number() || !c[1].is_number() || !c[2].is_number())
        throw std::runtime_error(file + ": 'color' must be [r, g, b]");
    for (int i = 0; i < 3; ++i) out[i] = c[i].get<int>();
}
