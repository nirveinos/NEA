#include "raylib.h"
#include "raymath.h"

#include "Player.h"
#include "World.h"
#include "SceneManager.h"
#include "prototype.h"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "NEA game");
    SetTargetFPS(60);
    DisableCursor();

    // Create the models
    Model testObject = LoadModelFromMesh(GenMeshCube(10, 10, 10));
    Model playerModel = LoadModelFromMesh(GenMeshCube(5, 5, 5));

    // Create the player
    Player player(playerModel);
    player.position = {0, 2.5f, 0};

    // Create the camera
    Camera3D camera = {0};
    camera.position = {0, 0, 0};
    camera.target = {0, 0, 1};
    camera.up = {0, 1, 0};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;


    SceneManager sceneManager;
    SetupPrototype(sceneManager, player, camera, testObject);


    while (!WindowShouldClose()) {
        float delta = GetFrameTime();

        sceneManager.Play(player, camera, delta);   
    }

    CloseWindow();
    return 0;
}

 