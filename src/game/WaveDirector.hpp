#pragma once
#include "core/GameConfig.hpp"
#include "game/Enemy.hpp"
#include <algorithm>
#include <ranges>
#include <vector>


struct WaveDirector {
    float elapsed_time = 0.0f;
    float spawn_timer = 0.35f;
    float base_spawn_interval = 0.90f;
    float min_spawn_interval = 0.22f;

    float current_interval() const noexcept {
        float progress = std::clamp(elapsed_time / 180.0f, 0.0f, 1.0f);
        return base_spawn_interval - progress * (base_spawn_interval - min_spawn_interval);
    }

    EnemyType pick_enemy_type() const noexcept {
        int roll = GetRandomValue(0, 99);
        if(elapsed_time < 12.0f) {
            return EnemyType::Swarmer;
        } else if(elapsed_time < 30.0f) {
            return roll < 75 ? EnemyType::Swarmer : EnemyType::Ranged;
        } else {
            return roll < 55 ? EnemyType::Swarmer : (roll < 80 ? EnemyType::Ranged : EnemyType::Tank);
        }
    }

    Vector2 random_perimeter_spawn() const noexcept {
        const float w = static_cast<float>(GameConfig::screen_width);
        const float h = static_cast<float>(GameConfig::screen_height);
        const float pad = GameConfig::arena_margin + 24.0f;

        int edge = GetRandomValue(0, 3);
        switch(edge) {
            case 0: // Top edge
                return Vector2{ GetRandomValue(static_cast<int>(pad), static_cast<int>(w - pad)), pad };
            case 1: // Right edge
                return Vector2{ w - pad, GetRandomValue(static_cast<int>(pad), static_cast<int>(h - pad)) };
            case 2: // Bottom edge
                return Vector2{ GetRandomValue(static_cast<int>(pad), static_cast<int>(w - pad)), h - pad };
            case 3: // Left edge
            default:
                return Vector2{ pad, GetRandomValue(static_cast<int>(pad), static_cast<int>(h - pad)) };
        }
    }

    void update(std::vector<Enemy>& enemies, float dt) {
        elapsed_time += dt;
        spawn_timer -= dt;

        while(spawn_timer <= 0.0f) {
            spawn_timer += current_interval();
            EnemyType type = pick_enemy_type();
            Vector2 spawn_pos = random_perimeter_spawn();
            enemies.push_back(make_enemy(type, spawn_pos));
        }
    }

    static auto active_enemies(const std::vector<Enemy>& enemies) {
        return enemies | std::views::filter([](const Enemy& e){ return e.alive; });
    }
};