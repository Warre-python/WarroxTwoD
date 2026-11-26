#include "game/Game.hpp"
#include "engine/Input.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "engine/AssetManager.hpp"
#include "engine/Mesh.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include "engine/Material.hpp"
#include "engine/GameObject.hpp"
#include <iostream>


Game::Game()
    : window(1920, 1080, "WarroxTwoD"), renderer(window) {

    
    init();
    run();
}

Game::~Game() {
}

void Game::init() {
    //  position          uv
    std::vector<float> vertices = {
        -1.0f,  1.0f,     0.0f, 1.0f,
        -1.0f, -1.0f,     0.0f, 0.0f,
         1.0f, -1.0f,     1.0f, 0.0f,
         1.0f,  1.0f,     1.0f, 1.0f
    };

    std::vector<unsigned int> indices = { 0, 1, 2, 0, 2, 3 };

    // Let AssetManager own the mesh, or manage it via shared_ptr
    auto mesh = std::make_shared<Mesh>();
    mesh->setupMesh(vertices, indices);

    // 2. Load Shaders & Textures from AssetManager
    AssetManager::GetInstance().addShader("default", RESOURCES_PATH "shaders/default.glsl");
    AssetManager::GetInstance().addTexture("coin", RESOURCES_PATH "assets/sprites/coin.png");

    auto shader = AssetManager::GetInstance().getShader("default");
    auto texture = AssetManager::GetInstance().getTexture("coin");

    // 3. Create the Material using shared pointers
    auto material = std::make_shared<Material>(shader, texture);

    // 4. Push into your vector safely
    objects.push_back(GameObject(mesh, material));
}
void Game::run() {
    
    window.set_cursor_locked(false);
    window.show();
    
  
    
    while (!window.should_close()) {
        // 1. Calculate Delta Time
        float currentFrameTime = static_cast<float>(glfwGetTime());
        dt = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;

        if (dt > 0.1f) dt = 0.1f;

        // 2. Poll all OS events (CRITICAL)
        glfwPollEvents();

        // 3. Update game logic
        update();

        // 4. Render frame
        render();
    }
}

void Game::update() {
    float fps = 1.0f / dt;
    std::string titleText = "WarroxTwoD - FPS: " + std::to_string(static_cast<int>(fps));
    window.set_title(titleText);

    for (GameObject& object : objects) {
        object.update(dt);
    }
}

void Game::render() {
    renderer.clear();

    for (auto& object : objects) {
        object.render(&renderer);
    }
    renderer.render();
}