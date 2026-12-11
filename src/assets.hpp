#pragma once
#include <string>
#include <unordered_map>
#include "raylib.h"

// Loads sprites from <root>/sprites/*.png and draws them by name.
//
// Naming convention: a sprite is found by its file name without ".png":
//   enemy_<enemy id>.png    e.g. enemy_grunt.png   (tower_<id>.png later)
// If a sprite does not exist, DrawSprite returns false and the caller draws a
// plain coloured shape instead, so the game always runs, with or without art.
//
// A "root" is a folder shaped like assets/. The default root is "assets";
// competitive entries are tried with `--assets entries/<round>/<name>`.
class Assets {
public:
    explicit Assets(std::string root) : root_(std::move(root)) {}
    ~Assets() { Unload(); }
    Assets(const Assets&) = delete;
    Assets& operator=(const Assets&) = delete;

    // Needs an open window (textures live on the GPU).
    void Load();
    // Call before CloseWindow().
    void Unload();
    void Reload() { Unload(); Load(); }

    // Draws the sprite centred on `center`, scaled to size x size pixels.
    // Returns false (and draws nothing) if there is no sprite with that name.
    bool DrawSprite(const std::string& name, Vector2 center, float size,
                    Color tint = WHITE) const;

    const std::string& Root() const { return root_; }
    size_t SpriteCount() const { return sprites_.size(); }

private:
    std::string root_;
    std::unordered_map<std::string, Texture2D> sprites_;
};
