#pragma once

#include "raylib.h"
#include <vector>
#include <memory>
#include "Player.h"

BoundingBox getOverLappingBox(BoundingBox a, BoundingBox b);
class Object{
    public:
        virtual ~Object() = default;
        
        Vector3 position;
        Vector3 size;
        
        Model model;

        BoundingBox box;
        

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
        virtual ~Scene() = default;

        std::vector<std::unique_ptr<Object>> objects;
        bool finished = false;


        virtual void addObject(std::unique_ptr<Object> object);
        virtual void DrawScene();
        virtual void Update(Player& player, Camera3D& camera, float delta);
        virtual void DrawUI();
        virtual void updateCamera(Camera3D& camera, Player& player);
};

class GameScene : public Scene{
    public:
        InteractiveObject* nearbyObject = nullptr;

        void checkCollisions(Player& player);
        void Update(Player& player, Camera3D& camera, float delta) override;
        void DrawUI() override;
        void updateCamera(Camera3D& camera, Player& player) override;
};


struct CutsceneInstruction {
    Vector3 position;
    Vector3 target;
    Vector3 up;

    float time;

    bool completed = false;
};

class CutScene : public Scene {
    private:
        std::vector<CutsceneInstruction> instructions;

        int currentInstructionIndex = 0;
        float currentMovementTimer = 0.0f;

        bool started = false;
        Vector3 startPosition = {0, 0, 0};

    public:
        void Update(Player& player, Camera3D& camera,float delta) override;

        void addInstructions(const CutsceneInstruction newInstructions[],int number);
};
