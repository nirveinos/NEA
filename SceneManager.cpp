#include <array>
#include <memory>
#include "raylib.h"
#include "SceneManager.h"

void SceneManager::addScene(std::unique_ptr<Scene> scene){
    scenes.push(std::move(scene));
}

void SceneManager::Play(Player& player,Camera3D& camera,float delta) {
    if (currentScene == nullptr) {
        if (scenes.empty()) {
            BeginDrawing();
                ClearBackground(RAYWHITE);
                DrawText("All scenes finished", 250, 210, 30, DARKGRAY);
            EndDrawing();
            return;
        }
        currentScene = scenes.front().get();
    }

    if (currentScene->finished) {
        scenes.pop();
        currentScene = nullptr;

        if (scenes.empty()) {
            BeginDrawing();
                ClearBackground(RAYWHITE);
                DrawText("All scenes finished", 250, 210, 30, DARKGRAY);
            EndDrawing();
            return;
        }

        currentScene = scenes.front().get();
    }

    currentScene->Update(player, camera, delta);

    BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
            DrawGrid(10, 10);
            player.draw();
            currentScene->DrawScene();
        EndMode3D();

        currentScene->DrawUI();
    EndDrawing();
}