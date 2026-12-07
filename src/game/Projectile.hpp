#pragma once
#include "raylib.h"
#include <vector>

struct Projectile {
    Vector2 pos{};
    Vector2 vel{};
    float radius = 5.0f;
    float damage = 15.0f;
    float lifetime = 1.6f;
    bool alive = true;
};

void update_projectiles(std::vector<Projectile>& projectiles, float dt);
void render_projectiles(const std::vector<Projectile>& projectiles);