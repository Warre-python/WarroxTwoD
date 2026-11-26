#pragma once

#include "engine/Window.hpp"
#include "engine/Renderer.hpp"
#include "engine/AssetManager.hpp"
#include <vector>
#include "engine/GameObject.hpp"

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


	Window window;
	Renderer renderer;
	std::vector<GameObject> objects;
};