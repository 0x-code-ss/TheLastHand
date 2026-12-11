#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>
#include "raylib.h"
#include "assets.hpp"
#include "game.hpp"
#include "game_data.hpp"
#include "game_state.hpp"
#include "ui.hpp"

static void PrintUsage() {
    std::cout << "The Last Hand\n"
                 "Usage: the_last_hand [--validate] [--preview <level-id>] [--assets <folder>] [--seed <n>]\n"
                 "  (no option)            play\n"
                 "  --validate             check every file in data/ and the links between them, exit\n"
                 "  --preview <level-id>   show a level and watch enemies walk it (up/down: enemy), no game\n"
                 "  --assets <folder>      use sprites/ from this folder (default: assets)\n"
                 "  --seed <n>             fixed random seed, so a run can be replayed\n"
                 "Keys: R restart, TAB next level, F5 reload sprites, Esc quit\n";
}

int main(int argc, char** argv) {
    // ---- command line ----
    bool validateOnly = false, haveSeed = false;
    unsigned seed = 0;
    std::string previewId;
    std::string assetsRoot = "assets";
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--validate")) validateOnly = true;
        else if (!std::strcmp(argv[i], "--preview") && i + 1 < argc) previewId = argv[++i];
        else if (!std::strcmp(argv[i], "--assets") && i + 1 < argc) assetsRoot = argv[++i];
        else if (!std::strcmp(argv[i], "--seed") && i + 1 < argc) { seed = (unsigned)std::strtoul(argv[++i], nullptr, 10); haveSeed = true; }
        else { PrintUsage(); return 2; }
    }
    bool preview = !previewId.empty();
    if (!haveSeed) seed = std::random_device{}();

    // ---- load and validate all data (before opening a window, so errors are easy to read) ----
    std::vector<std::string> errors;
    GameData data = LoadGameData("data", errors);
    std::string problem = data.PlayableProblem();

    if (validateOnly) {
        for (const auto& e : errors) std::cout << "ERROR " << e << "\n";
        if (!problem.empty()) std::cout << "ERROR " << problem << "\n";
        if (errors.empty() && problem.empty())
            std::cout << "OK: " << data.levels.size() << " levels, " << data.runs.size() << " runs, "
                      << data.enemies.size() << " enemies, " << data.towers.size() << " towers, "
                      << data.damageTypes.size() << " damage types, "
                      << data.CardsInPool(kPoolWave).size() << " wave cards, "
                      << data.CardsInPool(kPoolLevelEnd).size() << " level-end cards, "
                      << data.waves.size() << " wave sets valid\n";
        return (errors.empty() && problem.empty()) ? 0 : 1;
    }
    for (const auto& e : errors) std::cerr << "Skipping bad file: " << e << "\n";
    if (!problem.empty()) { std::cerr << "Cannot start: " << problem << "\n"; return 1; }

    // The run to play. Preview mode walks through every level, so it uses a run made of all of them.
    RunDef devRun;
    devRun.id = "dev";
    for (const auto& lv : data.levels) devRun.levels.push_back(lv.id);
    const RunDef& run = preview ? devRun : data.runs[0];

    size_t curLevel = 0;
    if (preview) {
        bool found = false;
        for (size_t i = 0; i < data.levels.size(); ++i)
            if (data.levels[i].id == previewId) { curLevel = i; found = true; }
        if (!found) { std::cerr << "No valid level with id '" << previewId << "'\n"; return 1; }
    }

    InitWindow(kWorldW, kWorldH, "The Last Hand");
    SetTargetFPS(60);

    Assets assets(assetsRoot);
    assets.Load();

    // GameState is neither copyable nor movable (enemies point into it), so it lives on the heap.
    std::unique_ptr<GameState> game;
    UiState ui;
    size_t curEnemy = 0;   // preview mode: the enemy that walks the path
    auto resetDemo = [&] {
        game->enemies.clear();
        if (preview) game->enemies.emplace_back(data.enemies[curEnemy], game->path);
    };
    auto startGame = [&] {
        game = std::make_unique<GameState>(data, run, seed++);
        StartLevel(*game, static_cast<int>(curLevel));
        ui = UiState{};
        resetDemo();
    };
    startGame();

    while (!WindowShouldClose()) {
        float dt = std::min(GetFrameTime(), 0.05f);   // a long hitch must not skip enemies through the path

        if (IsKeyPressed(KEY_F5)) assets.Reload();
        if (IsKeyPressed(KEY_R)) startGame();
        if (IsKeyPressed(KEY_TAB)) { curLevel = (curLevel + 1) % run.levels.size(); startGame(); }

        if (!preview) {
            HandleInput(*game, ui);
            UpdateGame(*game, dt);
        } else {
            // preview: one enemy walks the path again and again; the game rules do not run
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)) {
                size_t n = data.enemies.size();
                curEnemy = IsKeyPressed(KEY_UP) ? (curEnemy + 1) % n : (curEnemy + n - 1) % n;
                resetDemo();
            }
            for (auto& e : game->enemies) e.Update(dt);
            if (game->enemies.empty() || game->enemies.front().ReachedEnd()) resetDemo();
        }

        BeginDrawing();
        DrawGame(*game, assets);
        if (preview) {
            const EnemyDef& ed = data.enemies[curEnemy];
            DrawText(TextFormat("PREVIEW: %s by %s", game->level->name.c_str(), game->level->author.c_str()),
                     10, 10, 18, RAYWHITE);
            DrawText(TextFormat("Enemy: %s (hp %d, speed %.0f)    up/down: enemy   TAB: next level   F5: reload sprites",
                                ed.name.c_str(), ed.hp, ed.speed), 10, 34, 16, RAYWHITE);
        } else {
            DrawUi(*game, ui);
            DrawText("R restart   TAB next level   F5 reload sprites", kWorldW - 330, kWorldH - 22, 14, Fade(RAYWHITE, 0.7f));
        }
        EndDrawing();
    }

    // GPU resources must be freed while the window still exists.
    assets.Unload();
    CloseWindow();
    return 0;
}
