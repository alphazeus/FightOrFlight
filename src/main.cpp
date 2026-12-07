#include<iostream>

#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "core/GameConfig.hpp"
#include "game/Player.hpp"
#include "game/Projectile.hpp"
#include "game/weapons.hpp"
#include <vector>

int main(){
    constexpr int screen_width = GameConfig::screen_width;
    constexpr int screen_height = GameConfig::screen_height;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(screen_width, screen_height, "Fight Or Flight - Milestone 1");
    SetTargetFPS(60);

    rlImGuiSetup(true);

    Player player{};
    std::vector<Projectile> projectiles;
    projectiles.reserve(128);

    std::vector<WeaponVariant> weapons;
    weapons.emplace_back(BoltLauncher{});

    Color arena_bg = Color{ 18, 22, 0, 255 };
    bool show_debug = true;
    
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_F1)){
            show_debug = !show_debug;
        }

        player.update(GameConfig::fixed_dt);
        update_weapons(weapons, player, projectiles, GameConfig::fixed_dt);
        update_projectiles(projectiles, GameConfig::fixed_dt);

        BeginDrawing();
        ClearBackground(arena_bg);

        DrawRectangleLines(
            static_cast<int>(GameConfig::arena_margin),
            static_cast<int>(GameConfig::arena_margin),
            GameConfig::screen_width - static_cast<int>(GameConfig::arena_margin * 2),
            GameConfig::screen_height - static_cast<int>(GameConfig::arena_margin * 2),
            DARKGRAY
        );

        render_projectiles(projectiles);
        player.render();

        const char* dash_status = player.can_dash() ? "DASH: READY (SPACE)" : "DASH: RECHARGING...";
        Color status_color = player.can_dash() ? GREEN : GRAY;
        DrawText("WASD: Move | SPACE: Dash | F1: Inspector", 32, 30, 18, LIGHTGRAY);
        DrawText(dash_status, 32, 56, 18, status_color);

        rlImGuiBegin();
        if (show_debug) {
            ImGui::Begin("Milestone 1 Inspector");
            ImGui::Text("FPS: %d", GetFPS());
            ImGui::Separator();
            ImGui::SliderFloat("Move Speed", &player.move_speed, 80.0f, 600.0f, "%.0f px/s");
            ImGui::SliderFloat("Dash Speed", &player.dash_speed, 400.0f, 1400.0f, "%.0f px/s");
            ImGui::SliderFloat("Dash Duration", &player.dash_duration, 0.08f, 0.40f, "%.2f s");
            ImGui::SliderFloat("Invuln Duration", &player.invuln_duration, 0.10f, 0.60f, "%.2f s");
            ImGui::SliderFloat("Dash Cooldown", &player.dash_cooldown_duration, 0.20f, 3.00f, "%.2f s");
            ImGui::Separator();
            ImGui::Text("Invulnerable: %s", player.is_invulnerable() ? "YES" : "no");
            ImGui::Text("Cooldown left: %.2fs", player.dash_cooldown);
            if (auto* bolt = std::get_if<BoltLauncher>(&weapons.front())) {
                ImGui::Separator();
                ImGui::SliderFloat("Fire Interval", &bolt->fire_interval, 0.05f, 1.20f, "%.2f s");
                ImGui::SliderFloat("Bolt Speed", &bolt->projectile_speed, 200.0f, 1200.0f, "%.0f px/s");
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