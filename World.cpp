#include "raylib.h"
#include "World.h"
#include <iostream>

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

//object
Object::Object(void){
    size = (Vector3){0.0f,0.0f,0.0f};
    position = (Vector3){0.0f,0.0f,0.0f};

}
Object::Object(Vector3 Nposition,Model Nmodel){
    position = Nposition;
    model = Nmodel;

    box = GetModelBoundingBox(model);
    size = {box.max.x - box.min.x, box.max.y - box.min.y, box.max.z - box.min.z};
    position.y += (size.y/2);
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

void Object::draw(void){
    DrawModel(model,position,1.0f,GREEN);
    DrawBoundingBox(box, RED);
};

void Object::Interact(void){
    //just so that the interact works
};

//interactive object
InteractiveObject::InteractiveObject()
    :Object()
{
    interacted = false;
}
InteractiveObject::InteractiveObject(Vector3 Nposition, Model Nmodel)
: Object(Nposition,Nmodel)
{
    interacted = false;
}

void InteractiveObject::Interact(void){
    interacted = true;
    std::cout<<"interacted with object"<<std::endl;
}

//scene
void Scene::addObject(std::unique_ptr<Object> object)
{
    objects.emplace_back(std::move(object));
}

void Scene::DrawScene()
{
    for (auto& object : objects)
    {
        object->draw();
    }
}

void Scene::Update(Player& player , Camera3D& camera , float delta){
}

void Scene::DrawUI(){
}

void Scene::updateCamera(Camera3D& camera, Player& player){
}

//gamescene
void GameScene::checkCollisions(Player& player , float dt){
    for (auto& objectPtr : objects)
    {
        Object& object = *objectPtr;
        NPC* npc = dynamic_cast<NPC*>(objectPtr.get());
        if (npc != nullptr) {
            npc->shouldStop = CheckCollisionBoxSphere(npc->box,player.position,player.interactionRadius);
            if (npc->shouldStop) {
                nearbyNPC = npc;
            }
            else if (nearbyNPC == npc) {
                nearbyNPC = nullptr;
            }
        }

        if(CheckCollisionBoxes(player.box,object.box)){
            BoundingBox overlap = getOverLappingBox(player.box,object.box);
            float overlapX = overlap.max.x - overlap.min.x;
            float overlapY = overlap.max.y - overlap.min.y;
            float overlapZ = overlap.max.z - overlap.min.z;
            
            float minOverlap = fminf(overlapX,fminf(overlapY,overlapZ));
            float down = player.verticalVelocity > 0 ? 1.0f : -0.25f;
            if (minOverlap == overlapX){
                if (player.position.x < object.position.x)
                    player.position.x -= overlapX;
                else
                    player.position.x += overlapX;
                
                player.verticalVelocity -= object.sideFriction * dt * down;
            }
            else if (minOverlap == overlapY)
            {
                if (player.position.y >= object.position.y)
                {
                    player.position.y += overlapY;

                    player.verticalVelocity = 0.0f;
                    player.onGround = true;
                }
                else
                {
                    player.position.y -= overlapY;

                    if (player.verticalVelocity > 0.0f)
                        player.verticalVelocity = 0.0f;
                }
            }
            else if (minOverlap == overlapZ){
                if (player.position.z < object.position.z)
                    player.position.z -= overlapZ;
                else
                    player.position.z += overlapZ;
                player.verticalVelocity -= object.sideFriction * dt * down;
            }
        }
    }
    if (currentInteraction == nullptr) {
        if (interactions.empty()) {
            near = false;
            return;
        }

        currentInteraction = interactions.front();
    }

    near = CheckCollisionBoxSphere(
        currentInteraction->box,
        player.position,
        player.interactionRadius
    );

    if (!near) return;

    if (IsKeyPressed(KEY_E)) {
        currentInteraction->Interact();

        if (currentInteraction->interacted) {
            interactions.pop();

            if (interactions.empty()) {
                currentInteraction = nullptr;
                finished = true;
            } else {
                currentInteraction = interactions.front();
            }
        }
    }
}

void GameScene::Update(Player& player , Camera3D& camera , float delta){
    player.move(delta);

    for (auto& object : objects) {
        NPC* npc = dynamic_cast<NPC*>(object.get());

        if (npc != nullptr) {
            npc->move(delta);
        }
    }
    checkCollisions(player , delta);
    updateCamera(camera,player);
}

void GameScene::DrawUI()
{
    if (nearbyNPC != nullptr && nearbyNPC != currentInteraction) {
        const char* message =
            "Sorry, you must complete something before you come back";

        int fontSize = 20;
        int padding = 20;
        int textWidth = MeasureText(message, fontSize);
        int boxWidth = textWidth + padding * 2;
        int boxHeight = fontSize + padding * 2;

        int screenX = (GetScreenWidth() - boxWidth) / 2;
        int screenY = GetScreenHeight() - 120;

        DrawRectangle(
            screenX, screenY,
            boxWidth, boxHeight,
            Fade(BLACK, 0.8f)
        );

        DrawText(
            message,
            screenX + padding,
            screenY + padding,
            fontSize,
            WHITE
        );

        return;
    }

    if (!near || currentInteraction == nullptr) return;

    const char* message = "[E] Press E to interact";

    NPC* npc = dynamic_cast<NPC*>(currentInteraction);

    if (npc != nullptr && npc->interacting) {
        if (npc->currentDialogueIndex < npc->dialogue.size()) {
            message = npc->dialogue[npc->currentDialogueIndex].c_str();
        }
    }

    int fontSize = 20;
    int padding = 20;

    int textWidth = MeasureText(message, fontSize);

    int boxWidth = textWidth + padding * 2;
    int boxHeight = fontSize + padding * 2;

    int screenX = (GetScreenWidth() - boxWidth) / 2;
    int screenY = GetScreenHeight() - 120;

    DrawRectangle(
        screenX,
        screenY,
        boxWidth,
        boxHeight,
        Fade(BLACK, 0.8f)
    );

    DrawText(
        message,
        screenX + padding,
        screenY + padding,
        fontSize,
        WHITE
    );
}

void GameScene::updateCamera(Camera3D& camera, Player& player)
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

//cutscene
void CutScene::Update(Player& player,Camera3D& camera,float delta) {
    // Finish if there are no instructions left
    if (currentInstructionIndex >= instructions.size() || IsKeyPressed(KEY_SPACE)) {
        finished = true;
        return;
    }

    Instruction& instruction = instructions[currentInstructionIndex];

    if (!started) {
        startPosition = camera.position;
        currentMovementTimer = 0.0f;

        camera.target = instruction.target;
        camera.up = instruction.up;

        started = true;
        std::cout<<"Instruction"<<currentInstructionIndex<<"finished"<<std::endl;
    }

    currentMovementTimer += delta;

    float progress = 1.0f;

    if (instruction.time > 0.0f) {
        progress = Clamp(currentMovementTimer / instruction.time,0.0f,1.0f);
    }

    camera.position = Vector3Lerp(startPosition,instruction.position,progress);

    if (progress >= 1.0f) {
        currentInstructionIndex++;
        started = false;

        if (currentInstructionIndex >= instructions.size()) {
            finished = true;
        }
    }
}

void CutScene::addInstructions(const Instruction newInstructions[],int number) {
    for (int i = 0; i < number; i++) {
        instructions.emplace_back(newInstructions[i]);
    }
}

void NPC::move(float delta)
{
    if (interacting || path.empty() || shouldStop) return;

    Vector3 direction = Vector3Subtract(currentPath, position);
    float distance = Vector3Length(direction);

    if (distance < 0.1f) {
        currentPathIndex = (currentPathIndex + 1) % path.size();
        currentPath = path[currentPathIndex];
        return;
    }

    direction = Vector3Normalize(direction);
    position = Vector3Add(
        position,
        Vector3Scale(direction, speed * delta)
    );
    box.min = {
        position.x - size.x/2,
        position.y - size.y / 2.0f,
        position.z - size.z/2
    };

    box.max = {
        position.x + size.x/2,
        position.y + size.y / 2.0f,
        position.z + size.z/2
    };
}

void NPC::Interact()
{
    interacting = true;

    if (currentDialogueIndex + 1 >= dialogue.size()) {
        interacted = true;
        interacting = false;
        return;
    }

    currentDialogueIndex++;
}
NPC::NPC(Vector3 Nposition, Model Nmodel)
    : InteractiveObject(Nposition, Nmodel)
{
}