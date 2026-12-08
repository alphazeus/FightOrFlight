#pragma once
#include "raylib.h"
#include "game/Player.hpp"
#include <vector>

enum class EnemyType {
    Swarmer,
    Tank,
    Ranged
};

struct Enemy {
    EnemyType type = EnemyType::Swarmer;
    Vector2 pos{};
    Vector2 vel{};
    float radius = 14.0f;
    float hp = 30.0f;
    float max_hp = 30.0f;
    float speed = 135.0f;
    float contact_damage = 10.0f;
    float preferred_range = 0.0f;
    float flash_timer = 0.0f;
    bool is_stunned = false;
    bool alive = true;
};

Enemy make_enemy(EnemyType type, Vector2 spawn_pos);
void update_enemies(std::vector<Enemy>& enemies, const Player& player, float dt);
void render_enemies(const std::vector<Enemy>& enemies);