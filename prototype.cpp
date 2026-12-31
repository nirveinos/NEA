#include "prototype.h"
#include <memory>
#include <utility>

void SetupPrototype(
    SceneManager& sceneManager,
    Player& player,
    Camera3D& camera,
    Model testObject
) {
    auto intro = std::make_unique<CutScene>();

    Instruction introInstructions[] = {
        {{0, 10, -20}, {0, 0, 20}, {0, 1, 0}, 3.0f},
        {{-15, 8, -10}, player.position, {0, 1, 0}, 2.0f},
        {{-15, 8, -10.5}, player.position, {0, 1, 0}, 2.0f}
    };
    intro->addObject(
        std::make_unique<Object>(
            Vector3{20, 0, 30}, testObject
        )
    );
    auto interactive1 = std::make_unique<InteractiveObject>(
        Vector3{-20, 0, 30},
        testObject
    );
    intro->addObject(std::move(interactive1));
    intro->addInstructions(introInstructions, 3);
    sceneManager.addScene(std::move(intro));

    auto gameScene = std::make_unique<GameScene>();

    gameScene->addObject(
        std::make_unique<Object>(
            Vector3{20, 0, 30}, testObject
        )
    );

    auto interactive2 = std::make_unique<InteractiveObject>(
        Vector3{-20, 0, 30},
        testObject
    );

    auto npc = std::make_unique<NPC>(
        Vector3{-20, 0, -30},
        testObject
    );

    npc->dialogue = {
        "Hey there!",
        "Welcome to the prototype.",
        "That's all I have to say."
    };

    npc->path = {
        Vector3{-20, 5.0f, -30},
        Vector3{-10, 5.0f, -30}
    };

    npc->currentPathIndex = 0;
    npc->currentPath = npc->path[0];
    npc->speed = 2.0f;

    // Register non-owning pointers BEFORE moving ownership
    gameScene->interactions.push(interactive2.get());
    gameScene->interactions.push(npc.get());

    // Transfer ownership exactly once
    gameScene->addObject(std::move(interactive2));
    gameScene->addObject(std::move(npc));

    sceneManager.addScene(std::move(gameScene));

    auto outro = std::make_unique<CutScene>();

    Instruction outroInstructions[] = {
        {{0, 15, -15}, {0, 0, 20}, {0, 1, 0}, 3.0f}
    };
     outro->addObject(
        std::make_unique<Object>(
            Vector3{10, 0, 40}, testObject
        )
    );

    outro->addObject(
        std::make_unique<InteractiveObject>(
            Vector3{-10, 0, 40}, testObject
        )
    );
    outro->addInstructions(outroInstructions, 1);
    sceneManager.addScene(std::move(outro));

    auto gameScene2 = std::make_unique<GameScene>();

    auto interactive4 = std::make_unique<InteractiveObject>(Vector3{10, 0, 40}, testObject);
    auto interactive5 = std::make_unique<InteractiveObject>(Vector3{-10, 0, 40}, testObject);

    gameScene2->interactions.push(interactive4.get());
    gameScene2->interactions.push(interactive5.get());
    gameScene2->addObject(std::move(interactive4));
    gameScene2->addObject(std::move(interactive5));

    sceneManager.addScene(std::move(gameScene2));
}