#include "path.hpp"

void Path::Draw() const {
    for (size_t i = 0; i + 1 < points_.size(); ++i)
        DrawLineEx(points_[i], points_[i + 1], 28.0f, BEIGE);
    for (const auto& p : points_)
        DrawCircleV(p, 14.0f, BEIGE);   // rounds the corners
}

Path Path::FromLevel(const LevelDef& level) {
    std::vector<Vector2> pts;
    for (const auto& p : level.path) pts.push_back(Vector2{p.x, p.y});
    return Path(std::move(pts));
}
