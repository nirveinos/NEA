#include "raylib.h"
#include "raymath.h"
#include "Player.h"


#define GRAVITY 9.8f


Vector3 forward = {0.0f,0.0f,1.0f};

Player::Player(Model Nmodel){
    model = Nmodel;
    box = GetModelBoundingBox(model);
    size = {box.max.x - box.min.x, box.max.y - box.min.y, box.max.z - box.min.z};
    position.y += size.y/2;
    updateBox();
}

void Player::draw(void)
{
    DrawModelEx(model,position,(Vector3){0.0f,1.0f,0.0f},angle,(Vector3){1.0f,1.0f,1.0f},BLUE);
    DrawBoundingBox(box, RED);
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

    if (position.y <= size.y/2)
    {
        position.y = size.y/2;
        verticalVelocity = 0.0f;
        onGround = true;
        speed = regularSpeed;

    }

    angle = (-lookRotation.x) * RAD2DEG;
    
    updateBox();

    
}

void Player::updateBox(void)
{
    float radians = angle * DEG2RAD;

    float halfX = size.x / 2.0f;
    float halfZ = size.z / 2.0f;

    float rotatedHalfX =
        fabsf(cosf(radians)) * halfX +
        fabsf(sinf(radians)) * halfZ;

    float rotatedHalfZ =
        fabsf(sinf(radians)) * halfX +
        fabsf(cosf(radians)) * halfZ;

    box.min = {
        position.x - rotatedHalfX,
        position.y - size.y / 2.0f,
        position.z - rotatedHalfZ
    };

    box.max = {
        position.x + rotatedHalfX,
        position.y + size.y / 2.0f,
        position.z + rotatedHalfZ
    };
}