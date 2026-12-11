#include "run.hpp"

#include "common.hpp"
#include "json_util.hpp"

using json = nlohmann::json;

RunDef LoadRunFile(const std::string& file) {
    json j = ReadJsonFile(file);
    RunDef d;
    d.file = file;
    d.id = Require<std::string>(j, "id", file);
    d.name = GetOr<std::string>(j, "name", d.id, file);
    d.author = GetOr<std::string>(j, "author", "unknown", file);
    d.offerCount = GetOr<int>(j, "offer_count", d.offerCount, file);
    d.levels = Require<std::vector<std::string>>(j, "levels", file);
    return d;
}

std::vector<RunDef> LoadAllRuns(const std::string& dir, std::vector<std::string>& errors) {
    return LoadAllFrom<RunDef>(dir, errors, LoadRunFile);
}

static void ValidateOne(const RunDef& d, std::vector<std::string>& err) {
    auto add = [&](const std::string& msg) { err.push_back(d.file + ": " + msg); };
    if (!IsValidId(d.id))
        add("id must be 1-32 characters using only a-z, 0-9, '_' and '-' (got '" + d.id + "')");
    if (d.levels.empty() || d.levels.size() > static_cast<size_t>(kMaxRunLevels))
        add("needs 1-" + std::to_string(kMaxRunLevels) + " levels (has " +
            std::to_string(d.levels.size()) + ")");
    if (d.offerCount < kMinOfferCount || d.offerCount > kMaxOfferCount)
        add("offer_count must be " + std::to_string(kMinOfferCount) + "-" +
            std::to_string(kMaxOfferCount));
}

std::vector<std::string> ValidateRuns(const std::vector<RunDef>& defs,
                                      std::vector<RunDef>* valid) {
    return ValidateSet(defs, "run", ValidateOne, valid);
}
