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

        BoundingBox box;

        float angle;
        float speed = 10.0f;
        float airSpeed = 12.0f;
        float regularSpeed = 10.0f;
        float verticalVelocity = 0.0f;
        float jumpVelocity = 20.0f;
        float interactionRadius = 10.0f;

        bool alive;
        bool onGround;

        Player(Model Nmodel);
        void draw(void);
        void move(float dt);
        void updateBox(void);

};