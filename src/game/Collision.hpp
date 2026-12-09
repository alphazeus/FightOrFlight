#pragma once
#include "core/SpatialGrid.hpp"
#include "game/Enemy.hpp"
#include "game/Player.hpp"
#include "game/Projectile.hpp"
#include <vector>

inline bool circles_overlap(Vector2 a, float ra, Vector2 b, float rb) noexcept {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dist_sq = dx * dx + dy * dy;
    float radius_sum = ra + rb;
    return dist_sq < (radius_sum * radius_sum);
}

template <int Cols, int Rows, int MaxPerCell>
inline int resolve_collisions(SpatialGrid<Cols, Rows, MaxPerCell>& grid,
                              Player& player,
                              std::vector<Enemy>& enemies,
                              std::vector<Projectile>& projectiles) {
    grid.clear();
    for(int i = 0; i < static_cast<int>(enemies.size()); ++i) {
        if(enemies[static_cast<size_t>(i)].alive && enemies[static_cast<size_t>(i)].hp > 0.0f) {
            grid.insert(enemies[static_cast<size_t>(i)].pos, i);
        }
    }

    int kills_this_tick = 0;

    for (auto& proj : projectiles) {
        if(!proj.alive) continue;

        grid.visit_neighbours(proj.pos, [&](int enemy_index) {
            if(!proj.alive) return;

            Enemy& e = enemies[static_cast<size_t>(enemy_index)];
            if(!e.alive || e.hp <= 0.0f) return;

            if(circles_overlap(proj.pos, proj.radius, e.pos, e.radius)) {
                e.hp -= proj.damage;
                e.flash_timer = 0.07f;
                proj.alive = false;

                if(e.hp <= 0.0f) {
                    e.alive = false;
                    ++kills_this_tick;
                }
            }
        });
    }

    grid.visit_neighbours(player.pos, [&](int enemy_index) {
        Enemy& e = enemies[static_cast<size_t>(enemy_index)];
        if(!e.alive || e.hp <= 0.0f) return;

        if(circles_overlap(player.pos, player.radius, e.pos, e.radius)) {
            player.take_damage(e.contact_damage);
        }
    });

    std::erase_if(projectiles, [](const Projectile& p) { return !p.alive; });
    std::erase_if(enemies, [](const Enemy& e) { return !e.alive && e.hp <= 0.0f; });

    return kills_this_tick;
}