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

    CutsceneInstruction introInstructions[] = {
        {{0, 10, -20}, {0, 0, 20}, {0, 1, 0}, 3.0f},
        {{-15, 8, -10}, player.position, {0, 1, 0}, 2.0f},
        {{-15, 8, -10.5}, player.position, {0, 1, 0}, 2.0f}
    };
    intro->addObject(
        std::make_unique<Object>(
            Vector3{20, 0, 30}, testObject
        )
    );

    intro->addObject(
        std::make_unique<InteractiveObject>(
            Vector3{-20, 0, 30}, testObject
        )
    );

    intro->addInstructions(introInstructions, 3);
    sceneManager.addScene(std::move(intro));

    auto gameScene = std::make_unique<GameScene>();

    gameScene->addObject(
        std::make_unique<Object>(
            Vector3{20, 0, 30}, testObject
        )
    );

    gameScene->addObject(
        std::make_unique<InteractiveObject>(
            Vector3{-20, 0, 30}, testObject
        )
    );

    sceneManager.addScene(std::move(gameScene));

    auto outro = std::make_unique<CutScene>();

    CutsceneInstruction outroInstructions[] = {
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

    gameScene2->addObject(
        std::make_unique<Object>(
            Vector3{10, 0, 40}, testObject
        )
    );

    gameScene2->addObject(
        std::make_unique<InteractiveObject>(
            Vector3{-10, 0, 40}, testObject
        )
    );

    sceneManager.addScene(std::move(gameScene2));
}