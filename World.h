#pragma once

#include "raylib.h"
#include <vector>
#include <memory>
#include <queue>
#include "Player.h"

BoundingBox getOverLappingBox(BoundingBox a, BoundingBox b);
class NPC;

struct Instruction {
    Vector3 position;
    Vector3 target;
    Vector3 up = {0.0f,0.0f,0.0f};

    float time;

    bool completed = false;
};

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
        bool interacted;
        bool active = false;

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
        InteractiveObject* currentInteraction= nullptr;
        std::queue<InteractiveObject*> interactions;
        bool near = false;
        NPC* nearbyNPC = nullptr;


        void checkCollisions(Player& player , float dt);
        void Update(Player& player, Camera3D& camera, float delta) override;
        void DrawUI() override;
        void updateCamera(Camera3D& camera, Player& player) override;
};

class CutScene : public Scene {
    private:
        std::vector<Instruction> instructions;
        Vector3 startPosition = {0, 0, 0};

        int currentInstructionIndex = 0;

        float currentMovementTimer = 0.0f;

        bool started = false;
        

    public:
        void Update(Player& player, Camera3D& camera,float delta) override;

        void addInstructions(const Instruction newInstructions[],int number);
};

class NPC : public InteractiveObject{
    public:
        std::vector<Vector3> path;
        std::vector<std::string> dialogue;

        Vector3 currentPath;
        
        int currentPathIndex = 0;
        int currentDialogueIndex = -1;

        float speed;

        bool currentPathFinished = false;
        bool shouldStop = false;
        bool interacting = false;

        void move(float delta);
        void Interact() override;
        NPC(Vector3 Nposition, Model Nmodel);

};