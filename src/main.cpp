#include<iostream>

#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "core/GameConfig.hpp"
#include "core/SpatialGrid.hpp"
#include "game/Player.hpp"
#include "game/Projectile.hpp"
#include "game/Weapons.hpp"
#include "game/Enemy.hpp"
#include "game/WaveDirector.hpp"
#include "game/Collision.hpp"
#include <vector>

int main(){
    constexpr int screen_width = GameConfig::screen_width;
    constexpr int screen_height = GameConfig::screen_height;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(screen_width, screen_height, "Fight Or Flight - Milestone 1");
    SetTargetFPS(60);

    rlImGuiSetup(true);

    Player player{};
    WaveDirector wave_director{};
    SpatialGrid<16, 12> grid{
        static_cast<float>(GameConfig::screen_width),
        static_cast<float>(GameConfig::screen_height)
    };

    std::vector<Projectile> projectiles;
    projectiles.reserve(256);

    std::vector<Enemy> enemies;
    enemies.reserve(512);

    std::vector<WeaponVariant> weapons;
    weapons.emplace_back(BoltLauncher{});

    int total_kills = 0;
    Color arena_bg = Color{ 18, 22, 0, 255 };
    bool show_debug = true;
    
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_F1)){
            show_debug = !show_debug;
        }

        player.update(GameConfig::fixed_dt);
        wave_director.update(enemies, GameConfig::fixed_dt);
        update_enemies(enemies, player, GameConfig::fixed_dt);
        update_weapons(weapons, player, projectiles, GameConfig::fixed_dt);
        update_projectiles(projectiles, GameConfig::fixed_dt);

        total_kills += resolve_collisions(grid, player, enemies, projectiles);

        BeginDrawing();
        ClearBackground(arena_bg);

        DrawRectangleLines(
            static_cast<int>(GameConfig::arena_margin),
            static_cast<int>(GameConfig::arena_margin),
            GameConfig::screen_width - static_cast<int>(GameConfig::arena_margin * 2),
            GameConfig::screen_height - static_cast<int>(GameConfig::arena_margin * 2),
            DARKGRAY
        );

        render_enemies(enemies);
        render_projectiles(projectiles);
        player.render();

        char hud_buf[128];
        std::snprintf(hud_buf, sizeof(hud_buf), "HP: %.0f / %.0f   Kills: %d",
                      player.hp, player.max_hp, total_kills);
        DrawText(hud_buf, 32, 30, 20, RAYWHITE);
        DrawText("WASD: Move | Mouse: Aim | SPACE: Dash (i-frames) | F1: Inspector", 32, 56, 17, LIGHTGRAY);

        rlImGuiBegin();
        if (show_debug) {
            ImGui::Begin("Milestone 2 Inspector");
            ImGui::Text("FPS: %d", GetFPS());
            ImGui::Text("Run Time: %.1fs", wave_director.elapsed_time);
            ImGui::Text("Active Enemies: %zu", enemies.size());
            ImGui::Text("Active Projectiles: %zu", projectiles.size());
            ImGui::Separator();
            ImGui::SliderFloat("Base Spawn Interval", &wave_director.base_spawn_interval, 0.20f, 2.50f, "%.2f s");
            ImGui::SliderFloat("Move Speed", &player.move_speed, 80.0f, 600.0f, "%.0f px/s");
            ImGui::SliderFloat("Dash Cooldown", &player.dash_cooldown_duration, 0.20f, 3.00f, "%.2f s");

            if (auto* bolt = std::get_if<BoltLauncher>(&weapons.front())) {
                ImGui::Separator();
                ImGui::SliderFloat("Fire Interval", &bolt->fire_interval, 0.05f, 1.20f, "%.2f s");
            }
            ImGui::End();
        }
        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();

    return 0;
}