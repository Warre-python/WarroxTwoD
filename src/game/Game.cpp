#include "game/Game.hpp"
#include "engine/Input.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "engine/AssetManager.hpp"
#include "engine/Mesh.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include "engine/Material.hpp"
#include "engine/GameObject.hpp"
#include "engine/Settings.hpp"
#include "game/scenes/Menu.hpp"


Game::Game()
    : window(1920, 1080, "WarroxTwoD"), renderer(window) {

    
    init();
    run();
}

Game::~Game() {
    if (musicLoaded) {
        StopMusicStream(bgMusic);
        UnloadMusicStream(bgMusic);
        musicLoaded = false;
    }
    if (IsAudioDeviceReady()) {
        CloseAudioDevice();
    }
    sceneManager.clear();
    AssetManager::GetInstance().clear();
}

void Game::init() {
    Settings::load(RESOURCES_PATH "config.json");

    InitAudioDevice();
    if (IsAudioDeviceReady()) {
        bgMusic = LoadMusicStream(RESOURCES_PATH "assets/music/time_for_adventure.mp3");
        if (bgMusic.ctxData != nullptr) {
            bgMusic.looping = true;
            SetMusicVolume(bgMusic, 0.5f);
            PlayMusicStream(bgMusic);
            musicLoaded = true;
        }
    }

    sceneManager.setScene(std::make_shared<Menu>());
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

        // 3. Update Input state (must happen after glfwPollEvents)
        Input::update();

        // 4. Update game logic
        update();

        // 4. Render frame
        render();
    }
}

void Game::update() {
    if (musicLoaded) {
        UpdateMusicStream(bgMusic);
    }

    float fps = 1.0f / dt;

	fpsSum += fps;
	fpsCount++;

    timer += dt;
    if (timer >= 1.0f) {
        std::string titleText = "WarroxTwoD - FPS: " + std::to_string(static_cast<int>(fpsSum/fpsCount));
        window.set_title(titleText);
        timer = 0.0f;
        fpsSum = 0.0f;
        fpsCount = 0;
    }
    
    

    sceneManager.update(dt);
}

void Game::render() {
    renderer.clear();

    sceneManager.render(&renderer);
    renderer.present();
}

