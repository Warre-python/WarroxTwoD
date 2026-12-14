#include "game/scenes/LevelSelectScene.hpp"
#include "game/scenes/Menu.hpp"
#include "game/scenes/MainScene.hpp"
#include "game/scenes/Button.hpp"
#include "game/scenes/Level.hpp"
#include "engine/AssetManager.hpp"
#include "engine/SceneManager.hpp"
#include "engine/Text.hpp"
#include <filesystem>
#include <algorithm>
#include <vector>

namespace fs = std::filesystem;

void LevelSelectScene::init() {
	auto& assets = AssetManager::GetInstance();
	if (!assets.getShader("default")) {
		assets.addShader("default", RESOURCES_PATH "shaders/default.glsl");
	}

	camera.setPosition(glm::vec2(0.0f, 0.0f));

	auto title = std::make_shared<Text>(this, "Select Level", RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf", 128.0f);
	title->setColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	title->transform.setScale(glm::vec2(0.3f, 0.3f));
	addObject(title);
	glm::vec2 titleCenterOffset(
		title->collider.offsetX * title->transform.scale.x,
		title->collider.offsetY * title->transform.scale.y
	);
	title->transform.setPosition(glm::vec2(0.0f, 3.8f) - titleCenterOffset);

	std::vector<fs::path> levelFiles;
	fs::path levelsDir = RESOURCES_PATH "levels";
	if (fs::exists(levelsDir) && fs::is_directory(levelsDir)) {
		for (const auto& entry : fs::directory_iterator(levelsDir)) {
			if (entry.is_regular_file() && entry.path().extension() == ".json") {
				levelFiles.push_back(entry.path());
			}
		}
	}
	std::sort(levelFiles.begin(), levelFiles.end());

	float startY = 1.6f;
	float spacing = 1.8f;

	for (size_t i = 0; i < levelFiles.size(); ++i) {
		const std::string filepath = levelFiles[i].string();
		Level lvl;
		std::string displayName = levelFiles[i].stem().string();
		if (lvl.loadFromFile(filepath) && !lvl.levelName.empty()) {
			displayName = lvl.levelName;
		}

		auto btn = std::make_shared<Button>(this, displayName, RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
		btn->transform.setPosition(glm::vec2(0.0f, startY - static_cast<float>(i) * spacing));
		btn->transform.setScale(glm::vec2(7.0f, 1.3f));
		btn->setOnClick([this, filepath]() {
			if (sceneManager && !sceneManager->isTransitioning()) {
				sceneManager->transitionTo(std::make_shared<MainScene>(filepath), 0.5f);
			}
		});
		addObject(btn);
	}

	auto backButton = std::make_shared<Button>(this, "Back", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	backButton->transform.setPosition(glm::vec2(0.0f, -3.8f));
	backButton->transform.setScale(glm::vec2(5.0f, 1.3f));
	backButton->setOnClick([this]() {
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(std::make_shared<Menu>(), 0.5f);
		}
	});
	addObject(backButton);
}
