#include "game/Player.hpp"
#include "core/GameConfig.hpp"
#include "raymath.h"
#include <algorithm>
#include <iostream>

void Player::update(float dt) {
    // Update timers
    dash_timer = std::max(0.0f, dash_timer - dt);
    invuln_timer = std::max(0.0f, invuln_timer - dt);
    dash_cooldown = std::max(0.0f, dash_cooldown - dt);
    hurt_cooldown = std::max(0.0f, hurt_cooldown - dt);

    // Handle movement input
    Vector2 input{ 0.0f, 0.0f };
    if (IsKeyDown(KEY_W)) input.y -= 1.0f;
    if (IsKeyDown(KEY_S)) input.y += 1.0f;
    if (IsKeyDown(KEY_A)) input.x -= 1.0f;
    if (IsKeyDown(KEY_D)) input.x += 1.0f;

    // Normalize input direction
    if (Vector2LengthSqr(input) > 0.0001f) {
        facing_dir = Vector2Normalize(input);
        pos.x += facing_dir.x * move_speed * dt;
        pos.y += facing_dir.y * move_speed * dt;
    }

    // Handle dashing
    if (IsKeyPressed(KEY_SPACE) && can_dash()) {
        dash_timer = dash_duration;
        invuln_timer = invuln_duration;
        dash_cooldown = dash_cooldown_duration;
        dash_dir = facing_dir; // Dash in the direction the player is facing
    }

    // Apply dash movement if dashing
    if (is_dashing()) {
        pos.x += dash_dir.x * dash_speed * dt;
        pos.y += dash_dir.y * dash_speed * dt;
    }

    // Keep player within arena bounds
    pos.x = std::clamp(pos.x, GameConfig::arena_margin + radius, GameConfig::screen_width - GameConfig::arena_margin - radius);
    pos.y = std::clamp(pos.y, GameConfig::arena_margin + radius, GameConfig::screen_height - GameConfig::arena_margin - radius);
}

void Player::render() const {
    // Slightly brighter tint during dash
    Color body_color = is_dashing() ? ORANGE : SKYBLUE;
    DrawCircleV(pos, radius, body_color);

    if (is_invulnerable()) {
        DrawCircleLinesV(pos, radius + 6.0f, WHITE);
        DrawCircleLinesV(pos, radius + 7.0f, WHITE);
    }

    Vector2 tip{
        pos.x + facing_dir.x * (radius + 8.0f),
        pos.y + facing_dir.y * (radius + 8.0f)
    };
    DrawPoly(tip, 3, 5.0f, atan2f(facing_dir.y, facing_dir.x)*RAD2DEG, WHITE);

}