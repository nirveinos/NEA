#include "raylib.h"
#include "raymath.h"
#include "Player.h"


#define GRAVITY 9.8f


Vector3 forward = {0.0f,0.0f,1.0f};

Player::Player(Model Nmodel){
    model = Nmodel;
    box = GetModelBoundingBox(model);
    size = {box.max.x - box.min.x, box.max.y - box.min.y, box.max.z - box.min.z};
    box.min = {
        position.x - (size.x/2),
        position.y - (size.y/2),
        position.z - (size.z/2)
    };
    box.max = {
        position.x + (size.x/2),
        position.y + (size.y/2),
        position.z + (size.z/2)
    };
}

void Player::draw(void)
{
    DrawModelEx(model,(Vector3){position.x,position.y + (size.y/2),position.z},(Vector3){0.0f,1.0f,0.0f},angle,(Vector3){1.0f,1.0f,1.0f},BLUE);
}

void Player::move(float dt)
{
    int side = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
    int front =(IsKeyDown(KEY_W) - IsKeyDown(KEY_S));
    bool jumping = (IsKeyPressed(KEY_SPACE));

    Vector2 input = {(float)front,(float)side};

    Vector2 mouseDelta = GetMouseDelta();
    lookRotation.x += mouseDelta.x * 0.001;
    lookRotation.y += mouseDelta.y * 0.001;
    lookRotation.y = Clamp(lookRotation.y, -1.5f, 1.0f);

    Vector3 forward = (Vector3){ cosf(lookRotation.x), 0.0f, sinf(lookRotation.x) };
    Vector3 right = { -sinf(lookRotation.x), 0.f, cosf(lookRotation.x) };

    Vector3 desiredDirection = {
        input.x * forward.x + input.y * right.x,
        0.0f,
        input.x * forward.z + input.y * right.z
    };


    if (Vector3Length(desiredDirection) > 0.0f)
    {
        direction = Vector3Normalize(desiredDirection);
        position.x += direction.x * speed * dt;
        position.z += direction.z * speed * dt;
    }

    if (jumping && onGround)
    {
        verticalVelocity = jumpVelocity;
        onGround = false;
        speed = airSpeed;
    }

    verticalVelocity -= GRAVITY * dt;
    position.y += verticalVelocity * dt;

    if (position.y <= 0.0f)
    {
        position.y = 0.0f;
        verticalVelocity = 0.0f;
        onGround = true;
        speed = regularSpeed;

    }

    angle = (-lookRotation.x) * RAD2DEG;

    box.min = {
        position.x - (size.x/2),
        position.y - (size.y/2),
        position.z - (size.z/2)
    };
    box.max = {
        position.x + (size.x/2),
        position.y + (size.y/2),
        position.z + (size.z/2)
    };
}