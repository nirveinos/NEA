#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include "Player.h"
#include "World.h"

int screenWidth = 800;
int screenHeight = 450;



int main(void){
    
    InitWindow(screenWidth,screenHeight,"NEA game");
    Mesh a = GenMeshCube(10,10,10);
    Model testObject = LoadModelFromMesh(a);
    Scene testScene;
    testScene.addObject(std::make_unique<Object>((Vector3){20,0.0f,30.0f},testObject));
    testScene.addObject(std::make_unique<InteractiveObject>((Vector3){-20,0.0f,30.0f},testObject));


    //initializing player
    Mesh playerMesh = GenMeshCube(5.0f,5.0f,5.0f);
    Model playermodel = LoadModelFromMesh(playerMesh);
    Player player(playermodel);
    player.position = (Vector3){0.0f,0.0f,0.0f};

    //initializing camera
    Camera3D camera;
    camera.position = (Vector3){0.0f,0.0f,0.0f};
    camera.target = player.position;
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    camera.up = {0.0f, 1.0f, 0.0f};


    DisableCursor();
    SetTargetFPS(60);


    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();


        testScene.Play(player,camera,delta);


        BeginDrawing();
            ClearBackground(RAYWHITE);
            BeginMode3D(camera);
                DrawGrid(10,10);
                player.draw();
                testScene.DrawScene();
            EndMode3D();
            testScene.DrawUI();
        EndDrawing(); 
    }

    //once game has been closed
    CloseWindow();
    return 0;
}


