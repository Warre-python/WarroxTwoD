#pragma once

#include "engine/Window.hpp"
#include "engine/Renderer.hpp"
#include "engine/AssetManager.hpp"
#include <vector>
#include "engine/GameObject.hpp"
#include "engine/Scene.hpp"
#include <memory>
#include <glm/glm.hpp>
#include "engine/Mesh.hpp"

class Game {
public:
	Game();
	~Game();
	void init();
	void run();
	void update();
	void render();

	std::shared_ptr<Mesh> createTileMesh(int tileIndex, int imageWidth, int imageHeight, int tileSize = 16);

private:
	float dt = 0.0f;
	float lastFrameTime = 0.0f;


	Window window;
	Renderer renderer;
	Scene scene = Scene();
};