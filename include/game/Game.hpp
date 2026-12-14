#pragma once

#include "engine/Window.hpp"
#include "engine/Renderer.hpp"
#include "engine/AssetManager.hpp"
#include <vector>
#include "engine/GameObject.hpp"
#include "engine/SceneManager.hpp"
#include <memory>
#include <glm/glm.hpp>
#include "engine/Mesh.hpp"
#include <raudio.h>

class Game {
public:
	Game();
	~Game();
	void init();
	void run();
	void update();
	void render();

	
private:
	float dt = 0.0f;
	float lastFrameTime = 0.0f;

	float fpsSum = 0.0f;
	int fpsCount = 0;
	float timer = 0.0f;

	Window window;
	Renderer renderer;
	SceneManager sceneManager;
	Music bgMusic{};
	bool musicLoaded = false;
};