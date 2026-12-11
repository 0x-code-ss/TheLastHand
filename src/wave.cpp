#include "wave.hpp"

#include "common.hpp"
#include "json_util.hpp"

using json = nlohmann::json;

WaveSet LoadWaveFile(const std::string& file) {
    json j = ReadJsonFile(file);
    WaveSet s;
    s.file = file;
    s.id = Require<std::string>(j, "id", file);
    s.author = GetOr<std::string>(j, "author", "unknown", file);

    if (!j.contains("waves") || !j["waves"].is_array())
        throw std::runtime_error(file + ": missing required field 'waves' (a list)");
    for (const auto& w : j["waves"]) {
        WaveDef wave;
        if (!w.contains("groups") || !w["groups"].is_array())
            throw std::runtime_error(file + ": every wave needs a 'groups' list");
        for (const auto& g : w["groups"]) {
            SpawnGroup sg;
            sg.enemy = Require<std::string>(g, "enemy", file);
            sg.count = Require<int>(g, "count", file);
            sg.interval = GetOr<float>(g, "interval", sg.interval, file);
            sg.delay = GetOr<float>(g, "delay", sg.delay, file);
            wave.groups.push_back(sg);
        }
        s.waves.push_back(wave);
    }
    return s;
}

std::vector<WaveSet> LoadAllWaveSets(const std::string& dir, std::vector<std::string>& errors) {
    return LoadAllFrom<WaveSet>(dir, errors, LoadWaveFile);
}

static void ValidateOne(const WaveSet& s, std::vector<std::string>& err) {
    auto add = [&](const std::string& msg) { err.push_back(s.file + ": " + msg); };

    if (!IsValidId(s.id))
        add("id must be 1-32 characters using only a-z, 0-9, '_' and '-' (got '" + s.id + "')");
    if (s.waves.empty() || s.waves.size() > static_cast<size_t>(kMaxWaves))
        add("needs 1-" + std::to_string(kMaxWaves) + " waves (has " +
            std::to_string(s.waves.size()) + ")");
    for (size_t w = 0; w < s.waves.size(); ++w) {
        std::string wv = "wave " + std::to_string(w + 1) + ": ";
        const auto& groups = s.waves[w].groups;
        if (groups.empty() || groups.size() > static_cast<size_t>(kMaxGroupsPerWave))
            add(wv + "needs 1-" + std::to_string(kMaxGroupsPerWave) + " groups");
        for (size_t g = 0; g < groups.size(); ++g) {
            const SpawnGroup& sg = groups[g];
            std::string gr = wv + "group " + std::to_string(g + 1) + ": ";
            if (sg.count < 1 || sg.count > kMaxGroupCount)
                add(gr + "count must be 1-" + std::to_string(kMaxGroupCount));
            if (sg.interval < kMinSpawnInterval || sg.interval > kMaxSpawnInterval)
                add(gr + "interval must be 0.1-10 seconds");
            if (sg.delay < 0 || sg.delay > kMaxSpawnDelay)
                add(gr + "delay must be 0-60 seconds");
        }
    }
}

std::vector<std::string> ValidateWaveSets(const std::vector<WaveSet>& sets,
                                          std::vector<WaveSet>* valid) {
    return ValidateSet(sets, "wave set", ValidateOne, valid);
}
