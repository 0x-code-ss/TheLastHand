#include "wave_system.hpp"

void StartWave(GameState& state) {
    const WaveDef& wave = state.waves->waves[state.wave];
    state.spawner.time = 0.0f;
    state.spawner.spawned.assign(wave.groups.size(), 0);
    state.phase = Phase::Wave;
}

void UpdateSpawner(GameState& state, float dt) {
    if (state.phase != Phase::Wave) return;

    state.spawner.time += dt;
    const WaveDef& wave = state.waves->waves[state.wave];
    for (size_t i = 0; i < wave.groups.size(); ++i) {
        const SpawnGroup& group = wave.groups[i];
        int& spawned = state.spawner.spawned[i];
        // `while`, not `if`: several enemies can become due in the same frame.
        while (spawned < group.count &&
               state.spawner.time >= group.delay + spawned * group.interval) {
            state.enemies.emplace_back(*state.data.FindEnemy(group.enemy), state.path);
            ++spawned;
        }
    }
}

bool WaveFinished(const GameState& state) {
    if (state.phase != Phase::Wave) return false;

    const WaveDef& wave = state.waves->waves[state.wave];
    for (size_t i = 0; i < wave.groups.size(); ++i) {
        if (state.spawner.spawned[i] < wave.groups[i].count) return false;
    }
    return state.enemies.empty();
}