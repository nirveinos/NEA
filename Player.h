#pragma once
#include "raylib.h"
#include "raymath.h"

class Player{
    public:
        Vector3 position;
        Vector3 direction;
        Vector3 size;
        Vector3 lookRotation = {0.0f, 0.0f};

        Model model;

        float angle;
        float speed = 10.0f;
        float airSpeed = 5.0f;
        float regularSpeed = 10.0f;
        float verticalVelocity = 0.0f;

        bool alive;
        bool onGround;

        void draw(void);
        void move(float dt);

};