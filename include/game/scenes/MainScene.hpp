#pragma once
#include "engine/Scene.hpp"
#include "engine/AssetManager.hpp"
#include "engine/Input.hpp"
#include "engine/Settings.hpp"
#include "game/scenes/Player.hpp"
#include "game/scenes/WorldGenerator.hpp"
#include <glm/glm.hpp>
#include <iostream>

class MainScene : public Scene {
public:
    MainScene() = default;
    ~MainScene() = default;

    void update(float dt) override {
        
        
        camera.setPosition(getGameObjects().at(0)->transform.position);

        float scroll = Input::getMouseScrollOffset().y;
        if (scroll != 0.0f) {
            camera.setZoom(glm::max(0.1f, camera.zoom + scroll));
        }

        Scene::update(dt);
    }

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


        // Spawn player above the starting Plains platform (Player::init sets scale 200)
        auto player = std::make_shared<Player>(this);
        player->debugMaterial = debugMat;
        addObject(player);
        player->transform.setPosition(glm::vec2(0.0f, 1.0f));

        camera.setPosition(glm::vec2(0.0f, 1.0f));

        // Multi-biome platformer level (Plains -> Desert -> Gold -> Snow)
        std::vector<std::string> levelMap = {
            "..................................................",
            ".............?..................Q.......!....I....",
            "............ggg......q.........GGG.....nnn..nnn...",
            ".......?............DDD..a....ooO.....www..WWW....",
            "....gggg.[=]..ggg..aaaa.<->..oooo.(_)wwww..WWW....",
            "ggggddddsssssddddssaaaaeeeessooooOOOOwwwwWWWWWssss"
        };

        const float tileSize = 1.0f;
        WorldGenerator generator;
        auto grid = generator.generateFromMap(levelMap);
        generator.spawnWorld(*this, grid, material, tileSize, debugMat);

        
    }
};
