#include "damage_type.hpp"

#include "common.hpp"
#include "json_util.hpp"

using json = nlohmann::json;

DamageTypeDef LoadDamageTypeFile(const std::string& file) {
    json j = ReadJsonFile(file);
    DamageTypeDef d;
    d.file = file;
    d.id = Require<std::string>(j, "id", file);
    d.name = GetOr<std::string>(j, "name", d.id, file);
    d.author = GetOr<std::string>(j, "author", "unknown", file);
    ReadColor(j, d.color, file);
    return d;
}

std::vector<DamageTypeDef> LoadAllDamageTypes(const std::string& dir,
                                              std::vector<std::string>& errors) {
    return LoadAllFrom<DamageTypeDef>(dir, errors, LoadDamageTypeFile);
}

static void ValidateOne(const DamageTypeDef& d, std::vector<std::string>& err) {
    auto add = [&](const std::string& msg) { err.push_back(d.file + ": " + msg); };
    if (!IsValidId(d.id))
        add("id must be 1-32 characters using only a-z, 0-9, '_' and '-' (got '" + d.id + "')");
    for (int i = 0; i < 3; ++i)
        if (d.color[i] < 0 || d.color[i] > 255) { add("color values must be 0-255"); break; }
}

std::vector<std::string> ValidateDamageTypes(const std::vector<DamageTypeDef>& defs,
                                             std::vector<DamageTypeDef>* valid) {
    return ValidateSet(defs, "damage type", ValidateOne, valid);
}
