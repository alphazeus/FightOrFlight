#include<iostream>

#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"

int main(){
    constexpr int screen_width = 1280;
    constexpr int screen_height = 720;

    InitWindow(screen_width, screen_height, "Fight Or Flight - Milestone 1");
    SetTargetFPS(60);

    rlImGuiSetup(true);

    Color arena_bg = Color{ 18, 22, 0, 255 };
    bool show_debug = true;
    
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_F1)){
            show_debug = !show_debug;
        }

        BeginDrawing();
        ClearBackground(arena_bg);

        // Arena border guide so you can see the playable bounds immediately
        DrawRectangleLines(16, 16, screen_width - 32, screen_height - 32, DARKGRAY);
        DrawText("Milestone 1: Window + Raylib + rlImGui Ready", 32, 30, 20, RAYWHITE);
        DrawText("Press F1 to toggle debug window", 32, 58, 16, LIGHTGRAY);

        rlImGuiBegin();
        if (show_debug) {
            ImGui::Begin("Milestone 1 Inspector");
            ImGui::Text("FPS: %d", GetFPS());
            ImGui::Text("Window: %dx%d", screen_width, screen_height);
            ImGui::End();
        }
        rlImGuiEnd();

        EndDrawing();
    }

    rlImGuiShutdown();
    CloseWindow();

    return 0;
}