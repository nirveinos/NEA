#pragma once

#include "raylib.h"
#include <vector>
#include <memory>
#include <utility>
#include "Player.h"

BoundingBox getOverLappingBox(BoundingBox a, BoundingBox b);
typedef enum {
    REGULAR,
    INTERACTIVE
}objectType;
class Object{
    public:
        virtual ~Object() = default;
        
        Vector3 position;
        Vector3 size;
        
        Model model;

        BoundingBox box;
        
        objectType type = REGULAR;

        float sideFriction = 20.0f;

        Object();
        Object(Vector3 Nposition,Model Nmodel);
        void draw(void);
        virtual void Interact();
        
};

class InteractiveObject : public Object{
    public:
        bool interacting;
        InteractiveObject();
        InteractiveObject(Vector3 Nposition,Model model);
        void Interact(void) override;

};

class Scene{
    public:
        std::vector<std::unique_ptr<Object>> objects;
        InteractiveObject* nearbyObject = nullptr;


        void addObject(std::unique_ptr<Object> object);
        void DrawScene(void);
        void checkCollisions(Player& player);
        void Play(Player& player, Camera3D& camera, float delta);
        void DrawUI();
};


void updateCamera(Camera3D& camera, Player& player);