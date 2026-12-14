#include "game/scenes/Menu.hpp"
#include "game/scenes/Button.hpp"
#include "game/scenes/Level.hpp"
#include "game/scenes/Player.hpp"
#include "game/scenes/WorldGenerator.hpp"
#include "game/scenes/LevelSelectScene.hpp"
#include "game/scenes/SettingsScene.hpp"
#include "engine/AssetManager.hpp"
#include "engine/SceneManager.hpp"
#include "engine/Settings.hpp"
#include "engine/Text.hpp"
#include <iostream>

void Menu::init() {
	auto& assets = AssetManager::GetInstance();
	if (!assets.getShader("default")) {
		assets.addShader("default", RESOURCES_PATH "shaders/default.glsl");
	}
	if (!assets.getTexture("world")) {
		assets.addTexture("world", RESOURCES_PATH "assets/sprites/world_tileset.png");
	}

	if (Settings::debug_mode && !debugMat) {
		if (!assets.getShader("debug")) {
			assets.addShader("debug", RESOURCES_PATH "shaders/debug.glsl");
		}
		debugMat = std::make_shared<Material>(assets.getShader("debug"), nullptr);
	}

	auto worldMat = std::make_shared<Material>(assets.getShader("default"), assets.getTexture("world"));

	Level homeLevel;
	bool hasHomeLevel = homeLevel.loadFromFile(RESOURCES_PATH "homelevel.json");
	if (!hasHomeLevel) {
		std::cerr << "Failed to load homelevel.json\n";
	}

	glm::vec2 camCenter(10.5f, 8.5f);
	camera.setPosition(camCenter);

	auto title = std::make_shared<Text>(this, "WarroxTwoD", RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf",80.0f);
	title->setColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
	title->transform.setScale(glm::vec2(0.35f, 0.35f));
	addObject(title);
	glm::vec2 titleCenterOffset(
		title->collider.offsetX * title->transform.scale.x,
		title->collider.offsetY * title->transform.scale.y
	);
	title->transform.setPosition(glm::vec2(camCenter.x, 13) - titleCenterOffset);

	auto playButton = std::make_shared<Button>(this, "Play", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 80.0f);
	playButton->transform.setPosition(glm::vec2(camCenter.x, 10));
	playButton->transform.setScale(glm::vec2(6.0f, 1.5));
	playButton->setOnClick([this]() {
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(
				std::make_shared<LevelSelectScene>(),
				0.5f,
				glm::vec2(0.0f, -6.0f),
				0.35f
			);
		}
	});
	addObject(playButton);

	auto settingsButton = std::make_shared<Button>(this, "Settings", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 80.0f);
	settingsButton->transform.setPosition(glm::vec2(camCenter.x, 6));
	settingsButton->transform.setScale(glm::vec2(6.0f, 1.5f));
	settingsButton->setOnClick([this]() {
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(
				std::make_shared<SettingsScene>(),
				0.5f,
				glm::vec2(0.0f, -6.0f),
				0.35f
			);
		}
	});
	addObject(settingsButton);

	auto player = std::make_shared<Player>(this);
	player->debugMaterial = Settings::debug_mode ? debugMat : nullptr;
	player->setMovementEnabled(false);
	addObject(player);
	player->transform.setPosition(homeLevel.playerSpawn);

	if (hasHomeLevel) {
		WorldGenerator generator;
		generator.spawnLevel(*this, homeLevel, worldMat, Settings::debug_mode ? debugMat : nullptr);
	}
}

void Menu::update(float dt) {
	Scene::update(dt);
}
