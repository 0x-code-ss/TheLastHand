#include "level.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

#include "common.hpp"

using json = nlohmann::json;

// ---------------------------------------------------------------- loading ---

static Vec2 ReadPoint(const json& p, const std::string& file, const char* what) {
    if (!p.is_array() || p.size() != 2 || !p[0].is_number() || !p[1].is_number())
        throw std::runtime_error(file + ": every " + what + " must be [x, y] numbers");
    return Vec2{p[0].get<float>(), p[1].get<float>()};
}

LevelDef LoadLevel(const std::string& file) {
    std::ifstream f(file);
    if (!f) throw std::runtime_error(file + ": cannot open file");

    try {
        json j = json::parse(f);
        LevelDef d;
        d.file = file;
        d.id = j.at("id").get<std::string>();
        d.name = j.value("name", d.id);
        d.author = j.value("author", std::string("unknown"));
        d.startLives = j.value("start_lives", 10);
        d.waves = j.value("waves", std::string("default"));

        for (const auto& p : j.at("path")) d.path.push_back(ReadPoint(p, file, "path point"));
        for (const auto& s : j.at("slots")) {
            if (!s.is_object() || !s.contains("pos") || !s.contains("tower"))
                throw std::runtime_error(file + ": every slot must look like "
                                         "{\"pos\": [x, y], \"tower\": \"<tower id>\"}");
            SlotDef sd;
            sd.pos = ReadPoint(s["pos"], file, "slot pos");
            if (!s["tower"].is_string())
                throw std::runtime_error(file + ": slot 'tower' must be a tower id (text)");
            sd.tower = s["tower"].get<std::string>();
            d.slots.push_back(sd);
        }

        if (j.contains("background")) {
            const auto& b = j["background"];
            if (!b.is_array() || b.size() != 3)
                throw std::runtime_error(file + ": background must be [r, g, b]");
            for (int i = 0; i < 3; ++i) d.bg[i] = b[i].get<int>();
        }
        return d;
    } catch (const json::exception& e) {
        // nlohmann messages are already descriptive ("key 'id' not found", ...)
        throw std::runtime_error(file + ": " + e.what());
    }
}

std::vector<LevelDef> LoadAllLevels(const std::string& dir,
                                    std::vector<std::string>& errors) {
    std::vector<LevelDef> out;
    for (const auto& file : ListJsonFiles(dir, errors)) {
        try {
            out.push_back(LoadLevel(file));
        } catch (const std::exception& e) {
            errors.push_back(e.what());
        }
    }
    return out;
}

// ------------------------------------------------------------- geometry -----

static float Dist(Vec2 a, Vec2 b) { return std::hypot(a.x - b.x, a.y - b.y); }

static float DistPointSegment(Vec2 p, Vec2 a, Vec2 b) {
    float dx = b.x - a.x, dy = b.y - a.y;
    float len2 = dx * dx + dy * dy;
    if (len2 == 0.0f) return Dist(p, a);
    float t = ((p.x - a.x) * dx + (p.y - a.y) * dy) / len2;
    t = std::clamp(t, 0.0f, 1.0f);
    return Dist(p, Vec2{a.x + t * dx, a.y + t * dy});
}

static float Orient(Vec2 a, Vec2 b, Vec2 c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// True if segments ab and cd properly cross each other.
static bool Cross(Vec2 a, Vec2 b, Vec2 c, Vec2 d) {
    float o1 = Orient(a, b, c), o2 = Orient(a, b, d);
    float o3 = Orient(c, d, a), o4 = Orient(c, d, b);
    return (o1 * o2 < 0.0f) && (o3 * o4 < 0.0f);
}

static bool InBounds(Vec2 p) {
    return p.x >= 0 && p.x <= kWorldW && p.y >= 0 && p.y <= kWorldH;
}

static std::string Fmt(Vec2 p) {
    std::ostringstream s;
    s << "(" << p.x << ", " << p.y << ")";
    return s.str();
}

// ------------------------------------------------------------ validation ----

static void ValidateOne(const LevelDef& d, std::vector<std::string>& err) {
    auto add = [&](const std::string& msg) { err.push_back(d.file + ": " + msg); };

    // id
    if (!IsValidId(d.id))
        add("id must be 1-32 characters using only a-z, 0-9, '_' and '-' (got '" + d.id + "')");

    // misc fields
    if (d.startLives < 1 || d.startLives > 99) add("start_lives must be 1-99");
    for (int i = 0; i < 3; ++i)
        if (d.bg[i] < 0 || d.bg[i] > 255) { add("background values must be 0-255"); break; }

    // path
    const auto& P = d.path;
    if (P.size() < 2) add("path needs at least 2 points");
    if (P.size() > static_cast<size_t>(kMaxPathPoints))
        add("path has too many points (max " + std::to_string(kMaxPathPoints) + ")");
    for (size_t i = 0; i < P.size(); ++i)
        if (!InBounds(P[i]))
            add("path point " + std::to_string(i + 1) + " " + Fmt(P[i]) + " is outside the " +
                std::to_string(kWorldW) + "x" + std::to_string(kWorldH) + " window");
    for (size_t i = 0; i + 1 < P.size(); ++i)
        if (Dist(P[i], P[i + 1]) < 1.0f)
            add("path points " + std::to_string(i + 1) + " and " + std::to_string(i + 2) +
                " are the same spot");
    // A path that crosses itself is confusing to read, so we reject it.
    for (size_t i = 0; i + 1 < P.size(); ++i)
        for (size_t j = i + 2; j + 1 < P.size(); ++j)
            if (Cross(P[i], P[i + 1], P[j], P[j + 1]))
                add("path crosses itself (segment " + std::to_string(i + 1) + " and " +
                    std::to_string(j + 1) + ")");

    // slots
    const auto& S = d.slots;
    if (S.size() < static_cast<size_t>(kMinSlots) || S.size() > static_cast<size_t>(kMaxSlots))
        add("needs " + std::to_string(kMinSlots) + "-" + std::to_string(kMaxSlots) +
            " slots (has " + std::to_string(S.size()) + ")");
    for (size_t i = 0; i < S.size(); ++i) {
        std::string name = "slot " + std::to_string(i + 1) + " " + Fmt(S[i].pos);
        if (!InBounds(S[i].pos)) add(name + " is outside the window");
        if (!IsValidId(S[i].tower)) add(name + " needs a valid tower id");
        for (size_t k = 0; k + 1 < P.size(); ++k)
            if (DistPointSegment(S[i].pos, P[k], P[k + 1]) < kMinSlotToPath) {
                add(name + " is too close to the path (min " +
                    std::to_string(static_cast<int>(kMinSlotToPath)) + " px)");
                break;
            }
        for (size_t k = i + 1; k < S.size(); ++k)
            if (Dist(S[i].pos, S[k].pos) < kMinSlotSpacing)
                add(name + " is too close to slot " + std::to_string(k + 1) + " (min " +
                    std::to_string(static_cast<int>(kMinSlotSpacing)) + " px)");
    }
}

std::vector<std::string> ValidateLevels(const std::vector<LevelDef>& levels,
                                        std::vector<LevelDef>* valid) {
    std::vector<std::string> err;
    std::set<std::string> seen;
    if (valid) valid->clear();

    for (const auto& d : levels) {
        size_t before = err.size();
        ValidateOne(d, err);
        if (!seen.insert(d.id).second)
            err.push_back(d.file + ": id '" + d.id + "' is already used by another level");
        if (valid && err.size() == before) valid->push_back(d);
    }
    return err;
}
