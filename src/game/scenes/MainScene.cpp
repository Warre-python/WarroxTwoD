#include "game/scenes/MainScene.hpp"
#include "game/scenes/Menu.hpp"
#include "game/scenes/Button.hpp"
#include "game/scenes/Level.hpp"
#include "game/scenes/Player.hpp"
#include "game/scenes/WorldGenerator.hpp"
#include "engine/AssetManager.hpp"
#include "engine/Input.hpp"
#include "engine/SceneManager.hpp"
#include "engine/Settings.hpp"
#include "engine/Text.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <utility>
#include <vector>

MainScene::MainScene(std::string levelPath)
    : levelPath(std::move(levelPath)) {
}

void MainScene::init() {
    auto& assets = AssetManager::GetInstance();
    if (!assets.getShader("default")) {
        assets.addShader("default", RESOURCES_PATH "shaders/default.glsl");
    }
    if (!assets.getTexture("world")) {
        assets.addTexture("world", RESOURCES_PATH "assets/sprites/world_tileset.png");
    }

    if (Settings::debug_mode) {
        std::cout << "Debug mode is enabled.\n";
        if (!assets.getShader("debug")) {
            assets.addShader("debug", RESOURCES_PATH "shaders/debug.glsl");
        }
        debugMat = std::make_shared<Material>(assets.getShader("debug"), nullptr);
    } else {
        debugMat.reset();
    }

    auto shader = assets.getShader("default");
    auto texture = assets.getTexture("world");
    auto material = std::make_shared<Material>(shader, texture);

    Level level;
    if (!level.loadFromFile(levelPath)) {
        std::cerr << "Failed to load level: " << levelPath << "\n";
    } else {
        std::cout << "Loaded level: " << level.levelName << "\n";
    }

    auto player = std::make_shared<Player>(this);
    player->debugMaterial = debugMat;
    addObject(player);
    player->transform.setPosition(level.playerSpawn);

    camera.setPosition(level.playerSpawn);

    WorldGenerator generator;
    generator.spawnLevel(*this, level, material, debugMat);

    initPauseMenu();
}

void MainScene::initPauseMenu() {
    auto& assets = AssetManager::GetInstance();
    auto colorShader = assets.getShader("color");
    if (!colorShader) {
        assets.addShader("color", RESOURCES_PATH "shaders/color.glsl");
        colorShader = assets.getShader("color");
    }
    pauseBackdropMaterial = std::make_shared<Material>(colorShader, nullptr);

    std::vector<float> vertices = {
        -1.0f,  1.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f, -1.0f, 1.0f, 0.0f,
         1.0f,  1.0f, 1.0f, 1.0f
    };
    std::vector<unsigned int> indices = { 0, 1, 2, 0, 2, 3 };
    pauseBackdropMesh = std::make_shared<Mesh>();
    pauseBackdropMesh->setupMeshNoTexture(vertices, indices);

    pauseTitle = std::make_shared<Text>(this, "Paused", RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf", 128.0f);
    pauseTitle->setColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    pauseTitle->init();

    resumeButton = std::make_shared<Button>(this, "Resume", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
    resumeButton->init();
    resumeButton->setOnClick([this]() {
        isPaused = false;
    });

    mainMenuButton = std::make_shared<Button>(this, "Main Menu", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
    mainMenuButton->init();
    mainMenuButton->setOnClick([this]() {
        if (sceneManager && !sceneManager->isTransitioning()) {
            sceneManager->transitionTo(std::make_shared<Menu>(), 0.5f);
        }
    });

    updatePauseMenuLayout();
}

void MainScene::updatePauseMenuLayout() {
    float zoomScale = 100.0f / glm::max(0.1f, camera.zoom);
    glm::vec2 center = camera.position;

    if (pauseTitle) {
        pauseTitle->transform.setScale(glm::vec2(0.3f * zoomScale, 0.3f * zoomScale));
        glm::vec2 titleCenterOffset(
            pauseTitle->collider.offsetX * pauseTitle->transform.scale.x,
            pauseTitle->collider.offsetY * pauseTitle->transform.scale.y
        );
        pauseTitle->transform.setPosition(center + glm::vec2(0.0f, 2.5f * zoomScale) - titleCenterOffset);
    }

    if (resumeButton) {
        resumeButton->transform.setPosition(center + glm::vec2(0.0f, 0.4f * zoomScale));
        resumeButton->transform.setScale(glm::vec2(6.5f * zoomScale, 1.4f * zoomScale));
    }

    if (mainMenuButton) {
        mainMenuButton->transform.setPosition(center + glm::vec2(0.0f, -1.6f * zoomScale));
        mainMenuButton->transform.setScale(glm::vec2(6.5f * zoomScale, 1.4f * zoomScale));
    }
}

void MainScene::update(float dt) {
    if (Input::isKeyPressed(GLFW_KEY_ESCAPE)) {
        if (!sceneManager || !sceneManager->isTransitioning()) {
            isPaused = !isPaused;
        }
    }

    if (isPaused) {
        updatePauseMenuLayout();
        if (resumeButton) resumeButton->update(dt);
        if (mainMenuButton) mainMenuButton->update(dt);
        return;
    }

    if (!objects.empty()) {
        glm::vec2 targetPos = objects.at(0)->transform.position;
        float followSpeed = 5.0f;

        glm::vec2 newCameraPos = glm::mix(camera.position, targetPos, followSpeed * dt);
        camera.setPosition(newCameraPos);
        lastPosition = targetPos;
    }

    float scroll = Input::getMouseScrollOffset().y;
    if (scroll != 0.0f) {
        camera.setZoom(glm::max(0.1f, camera.zoom + scroll));
    }

    Scene::update(dt);
}

void MainScene::render(Renderer* renderer) {
    Scene::render(renderer);

    if (!isPaused || !renderer) return;

    if (pauseBackdropMesh && pauseBackdropMaterial) {
        renderer->renderOverlay(pauseBackdropMesh, pauseBackdropMaterial, glm::vec4(0.0f, 0.0f, 0.0f, 0.55f));
    }

    float width = static_cast<float>(renderer->getWindow().get_width());
    float height = static_cast<float>(renderer->getWindow().get_height());
    if (width <= 0.0f || height <= 0.0f) return;

    GLboolean depthEnabled = glIsEnabled(GL_DEPTH_TEST);
    if (depthEnabled) glDisable(GL_DEPTH_TEST);

    renderer->beginScene(camera.getView(), camera.getProjection(width, height));
    if (pauseTitle) pauseTitle->render(renderer);
    if (resumeButton) resumeButton->render(renderer);
    if (mainMenuButton) mainMenuButton->render(renderer);
    renderer->render();

    if (depthEnabled) glEnable(GL_DEPTH_TEST);
}
