#include "game/Projectile.hpp"
#include "core/GameConfig.hpp"
#include <vector>

void update_projectiles(std::vector<Projectile>& projectiles, float dt) {
    const float max_x = static_cast<float>(GameConfig::screen_width) - GameConfig::arena_margin;
    const float max_y = static_cast<float>(GameConfig::screen_height) - GameConfig::arena_margin;
    const float min_x = GameConfig::arena_margin;
    const float min_y = GameConfig::arena_margin;

    for (auto& p : projectiles)
    {
        if(!p.alive) continue;

        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.lifetime -= dt;

        if (p.lifetime <= 0.0f ||
            p.pos.x < min_x || p.pos.x > max_x ||
            p.pos.y < min_y || p.pos.y > max_y) {
            p.alive = false;
        }
    }

    std::erase_if(projectiles, [](const Projectile& p) { return !p.alive; });
}

void render_projectiles(const std::vector<Projectile>& projectiles) {
    for (const auto& p : projectiles)
    {
        if(!p.alive) continue;
        DrawCircleV(p.pos, p.radius, YELLOW);
    }
}