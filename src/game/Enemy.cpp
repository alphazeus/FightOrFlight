#include "game/Enemy.hpp"
#include "raymath.h"
#include <algorithm>
#include <cmath>

Enemy make_enemy(EnemyType type, Vector2 spawn_pos) {
    Enemy e{};
    e.type = type;
    e.pos = spawn_pos;
    e.alive = true;

    switch (type) {
        case EnemyType::Swarmer:
            e.radius = 13.0f;
            e.max_hp = 24.0f;
            e.hp = e.max_hp;
            e.speed = 155.0f;
            e.contact_damage = 10.0f;
            e.preferred_range = 0.0f;
            break;
        case EnemyType::Tank:
            e.radius = 22.0f;
            e.max_hp = 95.0f;
            e.hp = e.max_hp;
            e.speed = 72.0f;
            e.contact_damage = 20.0f;
            e.preferred_range = 0.0f;
            break;
        case EnemyType::Ranged:
            e.radius = 16.0f;
            e.max_hp = 42.0f;
            e.hp = e.max_hp;
            e.speed = 105.0f;
            e.contact_damage = 12.0f;
            e.preferred_range = 260.0f; // Ranged enemies prefer to stay at a distance
            break;
    }

    return e;
}

void update_enemies(std::vector<Enemy>& enemies, const Player& player, float dt) {
    for (auto& e : enemies) {
        if (!e.alive) continue;

        if(e.flash_timer > 0.0f) {
            e.flash_timer = std::max(0.0f, e.flash_timer - dt);
        }

        if (e.is_stunned) {
            e.vel = { 0.0f, 0.0f };
            continue;
        }

        Vector2 to_player{ player.pos.x - e.pos.x, player.pos.y - e.pos.y };
        float dist_sq = Vector2LengthSqr(to_player);
        if(dist_sq < 0.0001f) continue;

        float dist = std::sqrt(dist_sq);
        Vector2 dir{ to_player.x / dist, to_player.y / dist };

        if(e.type == EnemyType::Ranged && dist < e.preferred_range) {
            e.vel = { 0.0f, 0.0f }; // Stop moving if within preferred range
        } else {
            // Move towards the player
            e.vel = { dir.x * e.speed, dir.y * e.speed };
            e.pos.x += e.vel.x * dt;
            e.pos.y += e.vel.y * dt;
        }
    }
}

void render_enemies(const std::vector<Enemy>& enemies) {
    for (const auto& e : enemies) {
        if (!e.alive) continue;

        const bool flashing = e.flash_timer > 0.0f;

        switch (e.type) {
            case EnemyType::Swarmer: {
                Color fill = flashing ? WHITE : RED;
                // Triangle pointing along velocity (or right if stationary)
                float angle = (Vector2LengthSqr(e.vel) > 0.01f)
                    ? std::atan2(e.vel.y, e.vel.x) * RAD2DEG
                    : 0.0f;
                DrawPoly(e.pos, 3, e.radius + 2.0f, angle, fill);
                break;
            }

            case EnemyType::Tank: {
                Color fill = flashing ? WHITE : ORANGE;
                float size = e.radius * 1.85f;
                Rectangle rect{
                    e.pos.x - size * 0.5f,
                    e.pos.y - size * 0.5f,
                    size,
                    size
                };
                DrawRectangleRec(rect, fill);
                DrawRectangleLinesEx(rect, 2.0f, flashing ? RAYWHITE : GOLD);
                break;
            }

            case EnemyType::Ranged: {
                Color fill = flashing ? WHITE : PURPLE;
                DrawPoly(e.pos, 6, e.radius + 2.0f, 30.0f, fill);
                DrawPolyLines(e.pos, 6, e.radius + 2.0f, 30.0f, flashing ? RAYWHITE : VIOLET);
                break;
            }
        }
    }
}