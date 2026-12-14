#include "game/scenes/SettingsScene.hpp"
#include "game/scenes/Menu.hpp"
#include "game/scenes/Button.hpp"
#include "engine/AssetManager.hpp"
#include "engine/SceneManager.hpp"
#include "engine/Settings.hpp"
#include "engine/Text.hpp"

void SettingsScene::init() {
	auto& assets = AssetManager::GetInstance();
	if (!assets.getShader("default")) {
		assets.addShader("default", RESOURCES_PATH "shaders/default.glsl");
	}

	camera.setPosition(glm::vec2(0.0f, 0.0f));

	auto title = std::make_shared<Text>(this, "Settings", RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf", 128.0f);
	title->setColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	title->transform.setScale(glm::vec2(0.3f, 0.3f));
	addObject(title);
	glm::vec2 titleCenterOffset(
		title->collider.offsetX * title->transform.scale.x,
		title->collider.offsetY * title->transform.scale.y
	);
	title->transform.setPosition(glm::vec2(0.0f, 3.5f) - titleCenterOffset);

	auto makeDebugLabel = []() {
		return std::string("Debug Mode: ") + (Settings::debug_mode ? "ON" : "OFF");
	};



	auto debugButton = std::make_shared<Button>(this, makeDebugLabel(), RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 80.0f);
	debugButton->transform.setPosition(glm::vec2(0.0f, 0.5f));
	debugButton->transform.setScale(glm::vec2(7.0f, 1.0f));
	std::weak_ptr<Button> weakDebugBtn = debugButton;
	debugButton->setOnClick([weakDebugBtn, makeDebugLabel]() {
		Settings::debug_mode = !Settings::debug_mode;
		Settings::save(RESOURCES_PATH "config.json");
		if (auto btn = weakDebugBtn.lock()) {
			btn->setText(makeDebugLabel());
		}
	});
	addObject(debugButton);


	auto makeZoomLabel = []() {
		return std::string("Zoom: ") + std::to_string(static_cast<int>(Settings::zoom));
	};

	auto zoomButton = std::make_shared<Button>(this, makeZoomLabel(), RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 80.0f);
	zoomButton->transform.setPosition(glm::vec2(0.0f, -1.0f));
	zoomButton->transform.setScale(glm::vec2(7.0f, 1.0f));
	std::weak_ptr<Button> weakZoomBtn = zoomButton;
	zoomButton->setOnClick([weakZoomBtn, makeZoomLabel]() {
		if (Settings::zoom < 90.0f) Settings::zoom = 100.0f;
		else if (Settings::zoom < 120.0f) Settings::zoom = 125.0f;
		else if (Settings::zoom < 145.0f) Settings::zoom = 150.0f;
		else Settings::zoom = 75.0f;
		Settings::save(RESOURCES_PATH "config.json");
		if (auto btn = weakZoomBtn.lock()) {
			btn->setText(makeZoomLabel());
		}
	});
	addObject(zoomButton);

	auto backButton = std::make_shared<Button>(this, "Back", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 80.0f);
	backButton->transform.setPosition(glm::vec2(0.0f, -2.5f));
	backButton->transform.setScale(glm::vec2(7.0f, 1.0f));
	backButton->setOnClick([this]() {
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(std::make_shared<Menu>(), 0.5f);
		}
	});
	addObject(backButton);
}
