#pragma once

#include "raylib.h"
#include <vector>
#include "Player.h"

BoundingBox getOverLappingBox(BoundingBox a, BoundingBox b);
class Object{
    public:
        Vector3 position;
        Vector3 size;
        
        Model model;

        BoundingBox box;

        Object();
        Object(Vector3 Nposition,Model Nmodel);
        void draw(void);
        
};

class Scene{
    public:
        std::vector<Object> objects;

        void addObject(Object object);
        void LoadScene(Object level_objects[],int count);
        void DrawScene(void);
        void checkCollisions(Player& player);
};

