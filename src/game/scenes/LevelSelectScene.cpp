#include "game/scenes/LevelSelectScene.hpp"
#include "game/scenes/Menu.hpp"
#include "game/scenes/MainScene.hpp"
#include "game/scenes/LevelEditorScene.hpp"
#include "game/scenes/Button.hpp"
#include "game/scenes/Level.hpp"
#include "engine/AssetManager.hpp"
#include "engine/Input.hpp"
#include "engine/SceneManager.hpp"
#include "engine/Text.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <filesystem>
#include <algorithm>
#include <cctype>
#include <cmath>

namespace fs = std::filesystem;

namespace {
	std::string sanitizeFilename(const std::string& name) {
		std::string out;
		for (unsigned char c : name) {
			if (std::isalnum(c)) {
				out.push_back(static_cast<char>(std::tolower(c)));
			} else if (c == ' ' || c == '-' || c == '_') {
				out.push_back('_');
			}
		}
		if (out.empty()) out = "custom_level";
		return out;
	}
}

void LevelSelectScene::init() {
	auto& assets = AssetManager::GetInstance();
	if (!assets.getShader("default")) {
		assets.addShader("default", RESOURCES_PATH "shaders/default.glsl");
	}
	if (!assets.getShader("color")) {
		assets.addShader("color", RESOURCES_PATH "shaders/color.glsl");
	}

	camera.setPosition(glm::vec2(0.0f, 0.0f));
	initModals();
	rebuildLevelList();
}

void LevelSelectScene::initModals() {
	auto& assets = AssetManager::GetInstance();
	auto colorShader = assets.getShader("color");
	backdropMaterial = std::make_shared<Material>(colorShader, nullptr);
	boxMaterial = std::make_shared<Material>(colorShader, nullptr);

	std::vector<float> quadVerts = {
		-1.0f,  1.0f, 0.0f, 1.0f,
		-1.0f, -1.0f, 0.0f, 0.0f,
		 1.0f, -1.0f, 1.0f, 0.0f,
		 1.0f,  1.0f, 1.0f, 1.0f
	};
	std::vector<unsigned int> quadIndices = { 0, 1, 2, 0, 2, 3 };
	backdropMesh = std::make_shared<Mesh>();
	backdropMesh->setupMeshNoTexture(quadVerts, quadIndices);

	std::vector<float> boxVerts = {
		-0.5f,  0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, 0.0f, 0.0f,
		 0.5f, -0.5f, 1.0f, 0.0f,
		 0.5f,  0.5f, 1.0f, 1.0f
	};
	boxMesh = std::make_shared<Mesh>();
	boxMesh->setupMeshNoTexture(boxVerts, quadIndices);

	// Hover dropdown buttons for "..."
	dropdownEditButton = std::make_shared<Button>(this, "Edit", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	dropdownEditButton->transform.setScale(glm::vec2(2.3f, 0.9f));
	dropdownEditButton->init();
	dropdownEditButton->setOnClick([this]() {
		if (openDropdownIndex >= 0 && openDropdownIndex < static_cast<int>(levelRows.size())) {
			const std::string filepath = levelRows[openDropdownIndex].filepath;
			openDropdownIndex = -1;
			if (sceneManager && !sceneManager->isTransitioning()) {
				sceneManager->transitionTo(std::make_shared<LevelEditorScene>(filepath), 0.5f);
			}
		}
	});

	dropdownDeleteButton = std::make_shared<Button>(this, "Delete", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	dropdownDeleteButton->transform.setScale(glm::vec2(2.3f, 0.9f));
	dropdownDeleteButton->setMainColor(glm::vec4(0.95f, 0.55f, 0.55f, 1.0f));
	dropdownDeleteButton->setHoverColor(glm::vec4(1.0f, 0.7f, 0.7f, 1.0f));
	dropdownDeleteButton->setClickColor(glm::vec4(0.8f, 0.35f, 0.35f, 1.0f));
	dropdownDeleteButton->init();
	dropdownDeleteButton->setOnClick([this]() {
		if (openDropdownIndex >= 0 && openDropdownIndex < static_cast<int>(levelRows.size())) {
			const auto& row = levelRows[openDropdownIndex];
			std::string filepath = row.filepath;
			std::string name = row.displayName;
			openDropdownIndex = -1;
			openDeleteModal(filepath, name);
		}
	});

	// Delete confirmation modal
	deleteTitle = std::make_shared<Text>(this, "Delete Level?", RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf", 128.0f);
	deleteTitle->setColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	deleteTitle->transform.setScale(glm::vec2(0.24f, 0.24f));
	deleteTitle->init();

	deleteSubtitle = std::make_shared<Text>(this, "Are you sure?", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	deleteSubtitle->setColor(glm::vec4(0.85f, 0.85f, 0.85f, 1.0f));
	deleteSubtitle->transform.setScale(glm::vec2(0.18f, 0.18f));
	deleteSubtitle->init();
	{
		glm::vec2 off(deleteSubtitle->collider.offsetX * 0.18f, deleteSubtitle->collider.offsetY * 0.18f);
		deleteSubtitle->transform.setPosition(glm::vec2(0.0f, 0.7f) - off);
	}

	confirmDeleteButton = std::make_shared<Button>(this, "Delete", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	confirmDeleteButton->transform.setPosition(glm::vec2(-2.1f, -1.0f));
	confirmDeleteButton->transform.setScale(glm::vec2(3.6f, 1.2f));
	confirmDeleteButton->setMainColor(glm::vec4(0.95f, 0.4f, 0.4f, 1.0f));
	confirmDeleteButton->setHoverColor(glm::vec4(1.0f, 0.55f, 0.55f, 1.0f));
	confirmDeleteButton->setClickColor(glm::vec4(0.75f, 0.25f, 0.25f, 1.0f));
	confirmDeleteButton->init();
	confirmDeleteButton->setOnClick([this]() {
		if (!pendingDeletePath.empty()) {
			std::error_code ec;
			fs::remove(pendingDeletePath, ec);
			pendingDeletePath.clear();
		}
		modalMode = ModalMode::None;
		needsRebuild = true;
	});

	cancelDeleteButton = std::make_shared<Button>(this, "Cancel", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	cancelDeleteButton->transform.setPosition(glm::vec2(2.1f, -1.0f));
	cancelDeleteButton->transform.setScale(glm::vec2(3.6f, 1.2f));
	cancelDeleteButton->init();
	cancelDeleteButton->setOnClick([this]() {
		pendingDeletePath.clear();
		modalMode = ModalMode::None;
	});

	// Create level modal
	createTitle = std::make_shared<Text>(this, "New Level Name", RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf", 128.0f);
	createTitle->setColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	createTitle->transform.setScale(glm::vec2(0.24f, 0.24f));
	createTitle->init();
	{
		glm::vec2 off(createTitle->collider.offsetX * 0.24f, createTitle->collider.offsetY * 0.24f);
		createTitle->transform.setPosition(glm::vec2(0.0f, 2.0f) - off);
	}

	createInputText = std::make_shared<Text>(this, newLevelName, RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	createInputText->setColor(glm::vec4(0.1f, 0.1f, 0.1f, 1.0f));
	createInputText->transform.setScale(glm::vec2(0.2f, 0.2f));
	createInputText->init();

	confirmCreateButton = std::make_shared<Button>(this, "Create", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	confirmCreateButton->transform.setPosition(glm::vec2(-2.1f, -1.3f));
	confirmCreateButton->transform.setScale(glm::vec2(3.6f, 1.2f));
	confirmCreateButton->setMainColor(glm::vec4(0.55f, 0.95f, 0.55f, 1.0f));
	confirmCreateButton->setHoverColor(glm::vec4(0.7f, 1.0f, 0.7f, 1.0f));
	confirmCreateButton->setClickColor(glm::vec4(0.4f, 0.8f, 0.4f, 1.0f));
	confirmCreateButton->init();
	confirmCreateButton->setOnClick([this]() {
		confirmCreateLevel();
	});

	cancelCreateButton = std::make_shared<Button>(this, "Cancel", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	cancelCreateButton->transform.setPosition(glm::vec2(2.1f, -1.3f));
	cancelCreateButton->transform.setScale(glm::vec2(3.6f, 1.2f));
	cancelCreateButton->init();
	cancelCreateButton->setOnClick([this]() {
		modalMode = ModalMode::None;
	});
}

void LevelSelectScene::rebuildLevelList() {
	objects.clear();
	levelRows.clear();
	openDropdownIndex = -1;

	auto title = std::make_shared<Text>(this, "Select Level", RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf", 128.0f);
	title->setColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	title->transform.setScale(glm::vec2(0.3f, 0.3f));
	addObject(title);
	glm::vec2 titleCenterOffset(
		title->collider.offsetX * title->transform.scale.x,
		title->collider.offsetY * title->transform.scale.y
	);
	title->transform.setPosition(glm::vec2(0.0f, 4.0f) - titleCenterOffset);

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

	float startY = 2.2f;
	float spacing = 1.35f;

	for (size_t i = 0; i < levelFiles.size(); ++i) {
		const std::string filepath = levelFiles[i].string();
		Level lvl;
		std::string displayName = levelFiles[i].stem().string();
		if (lvl.loadFromFile(filepath) && !lvl.levelName.empty()) {
			displayName = lvl.levelName;
		}

		float rowY = startY - static_cast<float>(i) * spacing;

		auto playBtn = std::make_shared<Button>(this, displayName, RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
		playBtn->transform.setPosition(glm::vec2(-0.8f, rowY));
		playBtn->transform.setScale(glm::vec2(6.6f, 1.1f));
		playBtn->setOnClick([this, filepath]() {
			if (sceneManager && !sceneManager->isTransitioning()) {
				sceneManager->transitionTo(std::make_shared<MainScene>(filepath), 0.5f);
			}
		});
		addObject(playBtn);

		auto menuBtn = std::make_shared<Button>(this, "...", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
		menuBtn->transform.setPosition(glm::vec2(3.3f, rowY));
		menuBtn->transform.setScale(glm::vec2(1.2f, 1.1f));
		addObject(menuBtn);

		levelRows.push_back({ filepath, displayName, playBtn, menuBtn });
	}

	auto newLevelBtn = std::make_shared<Button>(this, "+ New Level", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	newLevelBtn->transform.setPosition(glm::vec2(-2.2f, -4.0f));
	newLevelBtn->transform.setScale(glm::vec2(4.4f, 1.2f));
	newLevelBtn->setMainColor(glm::vec4(0.65f, 0.95f, 0.65f, 1.0f));
	newLevelBtn->setHoverColor(glm::vec4(0.8f, 1.0f, 0.8f, 1.0f));
	newLevelBtn->setClickColor(glm::vec4(0.5f, 0.8f, 0.5f, 1.0f));
	newLevelBtn->setOnClick([this]() {
		openCreateModal();
	});
	addObject(newLevelBtn);

	auto backButton = std::make_shared<Button>(this, "Back", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	backButton->transform.setPosition(glm::vec2(2.6f, -4.0f));
	backButton->transform.setScale(glm::vec2(3.8f, 1.2f));
	backButton->setOnClick([this]() {
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(std::make_shared<Menu>(), 0.5f);
		}
	});
	addObject(backButton);
}

bool LevelSelectScene::isMouseOverDropdown(const glm::vec2& worldMouse) const {
	if (openDropdownIndex < 0 || openDropdownIndex >= static_cast<int>(levelRows.size())) {
		return false;
	}
	const auto& menuBtn = levelRows[openDropdownIndex].menuButton;
	glm::vec2 anchor = menuBtn->transform.position;
	// Combined area covering the "..." button and the dropdown panel to its right
	float minX = anchor.x - 0.65f;
	float maxX = anchor.x + 3.4f;
	float minY = anchor.y - 1.55f;
	float maxY = anchor.y + 0.65f;
	return worldMouse.x >= minX && worldMouse.x <= maxX && worldMouse.y >= minY && worldMouse.y <= maxY;
}

void LevelSelectScene::openDeleteModal(const std::string& filepath, const std::string& displayName) {
	pendingDeletePath = filepath;
	deleteTitle->setText("Delete \"" + displayName + "\"?");
	glm::vec2 off(
		deleteTitle->collider.offsetX * deleteTitle->transform.scale.x,
		deleteTitle->collider.offsetY * deleteTitle->transform.scale.y
	);
	deleteTitle->transform.setPosition(glm::vec2(0.0f, 1.7f) - off);
	modalMode = ModalMode::ConfirmDelete;
}

void LevelSelectScene::openCreateModal() {
	newLevelName = "New Level";
	cursorBlinkTimer = 0.0f;
	modalMode = ModalMode::CreateLevel;
}

void LevelSelectScene::confirmCreateLevel() {
	std::string trimmed = newLevelName;
	while (!trimmed.empty() && trimmed.front() == ' ') trimmed.erase(trimmed.begin());
	while (!trimmed.empty() && trimmed.back() == ' ') trimmed.pop_back();
	if (trimmed.empty()) trimmed = "New Level";

	fs::path levelsDir = RESOURCES_PATH "levels";
	std::error_code ec;
	fs::create_directories(levelsDir, ec);

	std::string base = sanitizeFilename(trimmed);
	fs::path targetPath = levelsDir / (base + ".json");
	int suffix = 1;
	while (fs::exists(targetPath)) {
		targetPath = levelsDir / (base + "_" + std::to_string(suffix++) + ".json");
	}

	Level starter;
	starter.levelName = trimmed;
	starter.tileSize = 1.0f;
	starter.playerSpawn = glm::vec2(3.0f, 2.2f);
	starter.map = {
		"................",
		"................",
		"................",
		"................",
		"................",
		"................",
		"gggggggggggggggg",
		"dddddddddddddddd"
	};
	starter.saveToFile(targetPath.string());

	modalMode = ModalMode::None;
	if (sceneManager && !sceneManager->isTransitioning()) {
		sceneManager->transitionTo(std::make_shared<LevelEditorScene>(targetPath.string()), 0.5f);
	}
}

void LevelSelectScene::update(float dt) {
	if (needsRebuild) {
		needsRebuild = false;
		rebuildLevelList();
	}

	if (modalMode == ModalMode::ConfirmDelete) {
		if (Input::isKeyPressed(GLFW_KEY_ESCAPE)) {
			pendingDeletePath.clear();
			modalMode = ModalMode::None;
			return;
		}
		if (confirmDeleteButton) confirmDeleteButton->update(dt);
		if (cancelDeleteButton) cancelDeleteButton->update(dt);
		return;
	}

	if (modalMode == ModalMode::CreateLevel) {
		if (Input::isKeyPressed(GLFW_KEY_ESCAPE)) {
			modalMode = ModalMode::None;
			return;
		}
		if (Input::isKeyPressed(GLFW_KEY_ENTER)) {
			confirmCreateLevel();
			return;
		}
		if (Input::isKeyPressed(GLFW_KEY_BACKSPACE) && !newLevelName.empty()) {
			newLevelName.pop_back();
		}
		const std::string& typed = Input::getTypedText();
		for (char c : typed) {
			if (newLevelName.size() < 24) {
				newLevelName.push_back(c);
			}
		}

		cursorBlinkTimer += dt;
		bool showCursor = static_cast<int>(cursorBlinkTimer * 2.0f) % 2 == 0;
		createInputText->setText(newLevelName + (showCursor ? "_" : ""));
		glm::vec2 off(
			createInputText->collider.offsetX * createInputText->transform.scale.x,
			createInputText->collider.offsetY * createInputText->transform.scale.y
		);
		createInputText->transform.setPosition(glm::vec2(0.0f, 0.35f) - off);

		if (confirmCreateButton) confirmCreateButton->update(dt);
		if (cancelCreateButton) cancelCreateButton->update(dt);
		return;
	}

	glm::vec2 worldMouse = Input::getMouseWorldPosition(camera);

	// Check if hovering a "..." button
	for (size_t i = 0; i < levelRows.size(); ++i) {
		if (Input::isMouseOver(levelRows[i].menuButton->collider, levelRows[i].menuButton->transform, camera)) {
			openDropdownIndex = static_cast<int>(i);
			break;
		}
	}

	if (openDropdownIndex >= 0 && !isMouseOverDropdown(worldMouse)) {
		openDropdownIndex = -1;
	}

	if (openDropdownIndex >= 0) {
		const glm::vec2 anchor = levelRows[openDropdownIndex].menuButton->transform.position;
		dropdownEditButton->transform.setPosition(anchor + glm::vec2(2.0f, 0.0f));
		dropdownDeleteButton->transform.setPosition(anchor + glm::vec2(2.0f, -1.0f));
		dropdownEditButton->update(dt);
		dropdownDeleteButton->update(dt);

		// Keep menuButton visuals updated, skip underlying clicks when cursor is in dropdown
		if (isMouseOverDropdown(worldMouse)) {
			return;
		}
	}

	Scene::update(dt);
}

void LevelSelectScene::render(Renderer* renderer) {
	Scene::render(renderer);

	if (!renderer) return;

	float width = static_cast<float>(renderer->getWindow().get_width());
	float height = static_cast<float>(renderer->getWindow().get_height());
	if (width <= 0.0f || height <= 0.0f) return;

	if (openDropdownIndex >= 0 && modalMode == ModalMode::None) {
		glClear(GL_DEPTH_BUFFER_BIT);
		renderer->beginScene(camera.getView(), camera.getProjection(width, height));

		dropdownEditButton->render(renderer);
		dropdownDeleteButton->render(renderer);

		if (boxMesh && boxMaterial) {
			const glm::vec2 anchor = levelRows[openDropdownIndex].menuButton->transform.position;
			Transform bgTf;
			bgTf.setPosition(anchor + glm::vec2(2.0f, -0.5f));
			bgTf.setScale(glm::vec2(2.6f, 2.2f));
			renderer->submit(boxMesh, boxMaterial, bgTf.getModelMatrix(), glm::vec4(0.12f, 0.14f, 0.18f, 0.95f));
		}

		renderer->render();
	}

	if (modalMode == ModalMode::None) return;

	if (backdropMesh && backdropMaterial) {
		renderer->renderOverlay(backdropMesh, backdropMaterial, glm::vec4(0.0f, 0.0f, 0.0f, 0.65f));
	}

	glClear(GL_DEPTH_BUFFER_BIT);
	renderer->beginScene(camera.getView(), camera.getProjection(width, height));

	if (modalMode == ModalMode::ConfirmDelete) {
		if (deleteTitle) deleteTitle->render(renderer);
		if (deleteSubtitle) deleteSubtitle->render(renderer);
		if (confirmDeleteButton) confirmDeleteButton->render(renderer);
		if (cancelDeleteButton) cancelDeleteButton->render(renderer);
	} else if (modalMode == ModalMode::CreateLevel) {
		if (createTitle) createTitle->render(renderer);
		if (createInputText) createInputText->render(renderer);
		if (boxMesh && boxMaterial) {
			Transform boxTf;
			boxTf.setPosition(glm::vec2(0.0f, 0.35f));
			boxTf.setScale(glm::vec2(8.0f, 1.3f));
			renderer->submit(boxMesh, boxMaterial, boxTf.getModelMatrix(), glm::vec4(0.95f, 0.95f, 0.95f, 1.0f));
		}
		if (confirmCreateButton) confirmCreateButton->render(renderer);
		if (cancelCreateButton) cancelCreateButton->render(renderer);
	}

	renderer->render();
}
