#pragma once

#include "raylib.h"
#include "World.h"
#include <queue>
#include <array>

class SceneManager{
    public:
            std::queue<std::unique_ptr<Scene>> scenes;
            Scene* currentScene = nullptr;

        void addScene(std::unique_ptr<Scene> scene);
        template <std::size_t N>
        void addScene(std::array<std::unique_ptr<Scene>, N> newScenes) {
            for (auto& scene : newScenes) {
                scenes.push(std::move(scene));
            }
        }
        void Play(Player& player, Camera3D& camera, float delta);

};