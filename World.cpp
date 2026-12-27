#include "raylib.h"
#include "World.h"

BoundingBox getOverLappingBox(BoundingBox a, BoundingBox b){
    BoundingBox overlap;
    overlap.min = {
        fmaxf(a.min.x,b.min.x),
        fmaxf(a.min.y,b.min.y),
        fmaxf(a.min.z,b.min.z)
    };
    overlap.max = {
        fminf(a.max.x,b.max.x),
        fminf(a.max.y,b.max.y),
        fminf(a.max.z,b.max.z)
    };
    return overlap;
}

Object::Object(void){
    size = (Vector3){0.0f,0.0f,0.0f};
    position = (Vector3){0.0f,0.0f,0.0f};

}
Object::Object(Vector3 Nposition,Model Nmodel){
    position = Nposition;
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

    position.y += (size.y/2);

}

void Object::draw(void){
    DrawModel(model,position,1.0f,BLUE);
};


void Scene::addObject(Object object){
    objects.emplace_back(object);
}

void Scene::LoadScene(Object level_objects[],int count){
    for(int i =0;i<count;i++){
        addObject(level_objects[i]);
    }
}

void Scene::DrawScene(void){
    int size = objects.size();
    if(size > 0){
        for(Object& object : objects){
            object.draw();
        }
    }
}
void Scene::checkCollisions(Player& player){
    for(Object& object : objects){
        if(CheckCollisionBoxes(player.box,object.box)){
            BoundingBox overlap = getOverLappingBox(player.box,object.box);
            float overlapX = overlap.max.x - overlap.min.x;
            float overlapY = overlap.max.y - overlap.min.y;
            float overlapZ = overlap.max.z - overlap.min.z;

            float minOverlap = fminf(overlapX,fminf(overlapY,overlapZ));

            if (minOverlap == overlapX){
                if (player.position.x < object.position.x)
                    player.position.x -= overlapX;
                else
                    player.position.x += overlapX;
            }
            else if (minOverlap == overlapY){
                if (player.position.y < object.position.y)
                    player.position.y -= overlapY;
                else
                    player.position.y += overlapY;
            }
            else if (minOverlap == overlapZ){
                if (player.position.z < object.position.z)
                    player.position.z -= overlapZ;
                else
                    player.position.z += overlapZ;
            }
        }
    }
}