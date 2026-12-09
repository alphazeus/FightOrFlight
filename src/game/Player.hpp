#pragma once
#include "raylib.h"
#include "raymath.h"

struct Player {
    Vector2 pos{ 640.0f, 360.0f };
    Vector2 facing_dir{1.0f, 0.0f};
    Vector2 dash_dir{ 1.0f, 0.0f };

    float radius = 16.0f;
    float move_speed = 260.0f;

    // Dash & Invulnerability parameters
    float dash_speed = 780.0f;
    float dash_duration = 0.18f;
    float invuln_duration = 0.25f;
    float dash_cooldown_duration = 1.10f;

    // Active countdown timers
    float dash_timer = 0.0f;
    float invuln_timer = 0.0f;
    float dash_cooldown = 0.0f;

    // Health parameters
    float hp = 100.0f;
    float max_hp = 100.0f;
    float hurt_cooldown = 0.0f;

    bool is_dashing() const noexcept { return dash_timer > 0.0f; }
    bool is_invulnerable() const noexcept { return invuln_timer > 0.0f; }
    bool can_dash() const noexcept { return dash_cooldown <= 0.0f && !is_dashing(); }

    void take_damage(float amount) noexcept {
        if(amount <= 0.0f || is_invulnerable() || hurt_cooldown > 0.0f) 
        {
            return;
        }
        hp = std::max(0.0f, hp - amount);
        hurt_cooldown = 0.35f;
        invuln_timer = std::max(invuln_timer, 0.35f);
    }

    void update(float dt);
    void render() const;
};