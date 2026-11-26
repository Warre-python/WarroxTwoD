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
    

    // Let AssetManager own the mesh, or manage it via shared_ptr
    auto mesh = createTileMesh(20, 256, 256, 16);
    

    // 2. Load Shaders & Textures from AssetManager
    AssetManager::GetInstance().addShader("default", RESOURCES_PATH "shaders/default.glsl");
    AssetManager::GetInstance().addTexture("world", RESOURCES_PATH "assets/sprites/world_tileset.png");

    auto shader = AssetManager::GetInstance().getShader("default");
    auto texture = AssetManager::GetInstance().getTexture("world");

   

    // 3. Create the Material using shared pointers
    auto material = std::make_shared<Material>(shader, texture);

    // 4. Push into your vector safely
    auto gameObject = std::make_shared<GameObject>(mesh, material);
    gameObject->transform.setScale(100.0f);
    scene.addObject(gameObject);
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

    scene.update(dt);
}

void Game::render() {
    renderer.clear();

    scene.render(&renderer);
}

inline std::shared_ptr<Mesh> Game::createTileMesh(int tileIndex, int imageWidth, int imageHeight, int tileSize) {
    int numColumns = imageWidth / tileSize;
    int numRows = imageHeight / tileSize;

    int adjustedIndex = tileIndex - 1;
    int col = adjustedIndex % numColumns;
    int row = adjustedIndex / numColumns;

    float uSize = 1.0f / static_cast<float>(numColumns);
    float vSize = 1.0f / static_cast<float>(numRows);

    float uMin = col * uSize;
    float uMax = (col + 1) * uSize;

    // Invert V coordinates: OpenGL origin is bottom-left, image files start top-left
    float vMin = 1.0f - ((row + 1) * vSize);
    float vMax = 1.0f - (row * vSize);

    

    std::vector<float> vertices = {
        // positions      // uv coordinates
        -0.5f,  0.5f,     uMin, vMax, // Top-Left
        -0.5f, -0.5f,     uMin, vMin, // Bottom-Left
         0.5f, -0.5f,     uMax, vMin, // Bottom-Right
         0.5f,  0.5f,     uMax, vMax  // Top-Right
    };

    std::vector<unsigned int> indices = {
        0, 1, 2,
        0, 2, 3
    };

    auto mesh = std::make_shared<Mesh>();
    mesh->setupMesh(vertices, indices);

    return mesh;
}