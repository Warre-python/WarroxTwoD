#pragma once
#include "engine/Scene.hpp"
#include "engine/AssetManager.hpp"
#include "engine/Input.hpp"
#include "engine/Settings.hpp"
#include "game/scenes/Level.hpp"
#include "game/scenes/Player.hpp"
#include "game/scenes/WorldGenerator.hpp"
#include <glm/glm.hpp>
#include <iostream>

class MainScene : public Scene {
public:
    MainScene() = default;
    ~MainScene() = default;

	glm::vec2 lastPosition = glm::vec2(0.0f);
    

    void init() override {
        AssetManager::GetInstance().addShader("default", RESOURCES_PATH "shaders/default.glsl");
        AssetManager::GetInstance().addTexture("world", RESOURCES_PATH "assets/sprites/world_tileset.png");

        if (Settings::debug_mode) {
            std::cout << "Debug mode is enabled.\n";
            AssetManager::GetInstance().addShader("debug", RESOURCES_PATH "shaders/debug.glsl");
            debugMat = std::make_shared<Material>(AssetManager::GetInstance().getShader("debug"), nullptr);
        }

        auto shader = AssetManager::GetInstance().getShader("default");
        auto texture = AssetManager::GetInstance().getTexture("world");
        auto material = std::make_shared<Material>(shader, texture);


        Level level;
        if (!level.loadFromFile(RESOURCES_PATH "levels/level1.json")) {
            std::cerr << "Failed to load level\n";
        } else {
            std::cout << "Loaded level: " << level.levelName << "\n";
        }

        // Spawn player at the level's spawn position
        auto player = std::make_shared<Player>(this);
        player->debugMaterial = debugMat;
        addObject(player);
        player->transform.setPosition(level.playerSpawn);

        camera.setPosition(level.playerSpawn);

        WorldGenerator generator;
        generator.spawnLevel(*this, level, material, debugMat);

        
    }

    void update(float dt) override {

        glm::vec2 targetPos = getGameObjects().at(0)->transform.position;
        float followSpeed = 5.0f; // Higher = faster catch-up

        // Smoothly move camera toward the object
        glm::vec2 newCameraPos = glm::mix(camera.position, targetPos, followSpeed * dt);
        camera.setPosition(newCameraPos);



        float scroll = Input::getMouseScrollOffset().y;
        if (scroll != 0.0f) {
            camera.setZoom(glm::max(0.1f, camera.zoom + scroll));
        }

        lastPosition = getGameObjects().at(0)->transform.position;
        Scene::update(dt);
    }
};
