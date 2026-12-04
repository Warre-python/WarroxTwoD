#pragma once
#include "engine/Scene.hpp"
#include "engine/AssetManager.hpp"
#include "engine/TileMesh.hpp" // Include the utility header here
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include "engine/Input.hpp"
#include "game/scenes/Player.hpp"

class MainScene : public Scene {
public:
    MainScene() = default;
    ~MainScene() = default;

    void update(float dt) override {
        
        
        if (Input::isKeyDown(GLFW_KEY_LEFT)) {
			camera.translate(glm::vec2(-200.0f * dt, 0.0f));
        } 
        if (Input::isKeyDown(GLFW_KEY_RIGHT)) {
            camera.translate(glm::vec2(200.0f * dt, 0.0f));
        }
        if (Input::isKeyDown(GLFW_KEY_UP)) {
            camera.translate(glm::vec2(0.0f, 200.0f * dt));
        }
        if (Input::isKeyDown(GLFW_KEY_DOWN)) {
            camera.translate(glm::vec2(0.0f, -200.0f * dt));
        }

        float scroll = Input::getMouseScrollOffset().y;
        if (scroll != 0.0f) {
            camera.setZoom(glm::max(0.1f, camera.zoom + scroll * 0.1f));
        }

        Scene::update(dt);
    }

    void init() override {
        

        AssetManager::GetInstance().addShader("default", RESOURCES_PATH "shaders/default.glsl");
        AssetManager::GetInstance().addTexture("world", RESOURCES_PATH "assets/sprites/world_tileset.png");

        auto shader = AssetManager::GetInstance().getShader("default");
        auto texture = AssetManager::GetInstance().getTexture("world");
        auto material = std::make_shared<Material>(shader, texture);

        // Call createTileMesh directly without needing Game::
        auto stone = createTileMesh(20, 16,16);
        auto stoneObject = std::make_shared<GameObject>(stone, material);
        stoneObject->transform.setScale(100.0f);
        stoneObject->transform.setPosition(glm::vec2(0, 0));
        

        addObject(stoneObject);

        auto grass = createTileMesh(1, 16, 16);
        auto grassObject = std::make_shared<GameObject>(grass, material);
        grassObject->transform.setScale(100.0f);
        grassObject->transform.setPosition(glm::vec2(100, 0));

        addObject(grassObject);


        auto question = createTileMesh(33, 16, 16);
        auto questionObject = std::make_shared<GameObject>(question, material);
        questionObject->transform.setScale(100.0f);
        questionObject->transform.setPosition(glm::vec2(200, 0));

        addObject(questionObject);


        auto player = std::make_shared<Player>(std::shared_ptr<Scene>(this));

        
        addObject(player);

        
    }
};