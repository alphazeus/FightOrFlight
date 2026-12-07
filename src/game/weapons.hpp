#pragma once
#include "raylib.h"
#include "raymath.h"
#include "game/Player.hpp"
#include "game/Projectile.hpp"
#include <variant>
#include <vector>

struct BoltLauncher {
    float fire_interval = 0.35f;
    float fire_timer = 0.0f;
    float projectile_speed = 540.0f;
    float damage = 15.0f;
    float lifetime = 1.5f;
};

using WeaponVariant = std::variant<BoltLauncher>;

template <class... Ts>
struct Overloaded : Ts... { using Ts::operator()...; };

inline Vector2 compute_aim_dir(const Player& player)
{
    Vector2 mouse = GetMousePosition();
    Vector2 to_mouse{ mouse.x - player.pos.x, mouse.y - player.pos.y };
    if (Vector2LengthSqr(to_mouse) > 0.0001f) {
        return Vector2Normalize(to_mouse);
    }
    return player.facing_dir;
}

inline void update_weapons(std::vector<WeaponVariant>& weapons,
                           const Player& player,
                           std::vector<Projectile>& projectiles,
                           float dt) {
    for (auto& weapon : weapons) {
        std::visit(Overloaded{
            [&](BoltLauncher& bolt) {
                bolt.fire_timer -= dt;
                if (bolt.fire_timer <= 0.0f) {
                    bolt.fire_timer = bolt.fire_interval;

                    Vector2 aim = compute_aim_dir(player);
                    Projectile p{};
                    p.pos = {
                        player.pos.x + aim.x * (player.radius + 4.0f),
                        player.pos.y + aim.y * (player.radius + 4.0f)
                    };
                    p.vel = {
                        aim.x * bolt.projectile_speed,
                        aim.y * bolt.projectile_speed
                    };
                    p.damage = bolt.damage;
                    p.lifetime = bolt.lifetime;
                    p.alive = true;

                    projectiles.push_back(p);
                }
            }
        }, weapon);
    }
}