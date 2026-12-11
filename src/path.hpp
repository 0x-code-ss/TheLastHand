#pragma once
#include <vector>
#include "level.hpp"
#include "raylib.h"

// The fixed enemy route: a list of waypoints enemies walk through in order.
class Path {
public:
    explicit Path(std::vector<Vector2> points) : points_(std::move(points)) {}
    static Path FromLevel(const LevelDef& level);   // waypoints from the level file

    const std::vector<Vector2>& Points() const { return points_; }
    void Draw() const;

private:
    std::vector<Vector2> points_;
};
