#pragma once
#include <string>
#include <vector>

// CONTRACT: waves. Owner of the logic: Main game logic track (wave_system.hpp).
// Data format: data/waves/<id>.json, described in the examples/ folder.
// A level picks a wave set by id ("waves": "default" in the level file).
// No raylib needed in this file.

// "Spawn `count` enemies of type `enemy`, one every `interval` seconds,
// starting `delay` seconds after the wave begins."
struct SpawnGroup {
    std::string enemy;       // enemy id
    int   count = 1;
    float interval = 1.0f;   // seconds between spawns in this group
    float delay = 0.0f;      // seconds after the wave starts
};

struct WaveDef {
    std::vector<SpawnGroup> groups;   // groups run at the same time
};

struct WaveSet {
    std::string id;                   // unique, [a-z0-9_-]
    std::string author = "unknown";
    std::string file;
    std::vector<WaveDef> waves;       // wave 1 first
};

// Runtime state of the spawner for the wave that is running.
struct SpawnerState {
    float time = 0.0f;                // seconds since the wave started
    std::vector<int> spawned;         // enemies already spawned, one entry per group
};

constexpr int   kMaxWaves = 30;
constexpr int   kMaxGroupsPerWave = 10;
constexpr int   kMaxGroupCount = 200;
constexpr float kMinSpawnInterval = 0.1f, kMaxSpawnInterval = 10.0f;
constexpr float kMaxSpawnDelay = 60.0f;

WaveSet LoadWaveFile(const std::string& file);
std::vector<WaveSet> LoadAllWaveSets(const std::string& dir, std::vector<std::string>& errors);
std::vector<std::string> ValidateWaveSets(const std::vector<WaveSet>& sets,
                                          std::vector<WaveSet>* valid = nullptr);
