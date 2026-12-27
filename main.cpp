#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include "Player.h"
#include "World.h"

int screenWidth = 800;
int screenHeight = 450;

void updateCamera(Camera3D& camera, Player& player);


int main(void){
    
    InitWindow(screenWidth,screenHeight,"NEA game");
    Mesh a = GenMeshCube(10,10,10);
    Model testObject = LoadModelFromMesh(a);
    Object object1 = Object((Vector3){20,0.0f,30.0f},testObject);
    Object objects[5];
    objects[0] = object1;
    Scene testScene;
    testScene.LoadScene(objects,1);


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


        player.move(delta);
        testScene.checkCollisions(player);
        updateCamera(camera,player);


        BeginDrawing();
            ClearBackground(RAYWHITE);
            BeginMode3D(camera);
                DrawGrid(10,10);
                player.draw();
                testScene.DrawScene();
            EndMode3D();
        EndDrawing(); 
    }

    //once game has been closed
    CloseWindow();
    return 0;
}

void updateCamera(Camera3D& camera, Player& player)
{
    float distance = 12.0f;
    float height = 5.0f;
    float sideOffset = 2.0f;

    float yaw = player.lookRotation.x;
    float upDown = player.lookRotation.y;


    float rightX = -sinf(yaw);
    float rightZ = cosf(yaw);

    camera.position = {
        player.position.x - cosf(yaw) * distance + rightX * sideOffset,
        player.position.y + player.size.y / 2.0f + height + sinf(upDown) * distance,
        player.position.z - sinf(yaw) * distance + rightZ * sideOffset
    };

    camera.target = {
        player.position.x + rightX * sideOffset,
        player.position.y + player.size.y /2,
        player.position.z + rightZ * sideOffset
    };
    camera.up = {0.0f, 1.0f, 0.0f};
}

