#include "game/scenes/LevelEditorScene.hpp"
#include "game/scenes/LevelSelectScene.hpp"
#include "game/scenes/MainScene.hpp"
#include "game/scenes/WorldGenerator.hpp"
#include "game/scenes/Button.hpp"
#include "engine/AssetManager.hpp"
#include "engine/Input.hpp"
#include "engine/SceneManager.hpp"
#include "engine/Text.hpp"
#include "engine/TileMesh.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <iostream>

LevelEditorScene::LevelEditorScene(std::string levelPath)
	: levelPath(std::move(levelPath)) {
}

void LevelEditorScene::init() {
	auto& assets = AssetManager::GetInstance();
	if (!assets.getShader("default")) {
		assets.addShader("default", RESOURCES_PATH "shaders/default.glsl");
	}
	if (!assets.getShader("color")) {
		assets.addShader("color", RESOURCES_PATH "shaders/color.glsl");
	}
	if (!assets.getTexture("world")) {
		assets.addTexture("world", RESOURCES_PATH "assets/sprites/world_tileset.png");
	}
	if (!assets.getTexture("knight")) {
		assets.addTexture("knight", RESOURCES_PATH "assets/sprites/knight.png");
	}

	uiCamera.setPosition(glm::vec2(0.0f, 0.0f));
	uiCamera.setZoom(100.0f);

	worldMaterial = std::make_shared<Material>(assets.getShader("default"), assets.getTexture("world"));
	colorMaterial = std::make_shared<Material>(assets.getShader("color"), nullptr);
	playerMaterial = std::make_shared<Material>(assets.getShader("default"), assets.getTexture("knight"));
	playerMesh = createTileMesh(1, 8, 8);

	std::vector<float> quadVerts = {
		-0.5f,  0.5f, 0.0f, 1.0f,
		-0.5f, -0.5f, 0.0f, 0.0f,
		 0.5f, -0.5f, 1.0f, 0.0f,
		 0.5f,  0.5f, 1.0f, 1.0f
	};
	std::vector<unsigned int> quadIndices = { 0, 1, 2, 0, 2, 3 };
	quadMesh = std::make_shared<Mesh>();
	quadMesh->setupMeshNoTexture(quadVerts, quadIndices);

	loadLevelData();
	initUI();
	rebuildBiomePalette();
	updateUILayout();
}

void LevelEditorScene::loadLevelData() {
	tiles.clear();
	if (!levelData.loadFromFile(levelPath)) {
		levelData.levelName = "Custom Level";
		levelData.tileSize = 1.0f;
		levelData.playerSpawn = glm::vec2(2.0f, 2.2f);
		levelData.map = {
			"................",
			"................",
			"gggggggggggggggg"
		};
	}

	int rows = static_cast<int>(levelData.map.size());
	for (int r = 0; r < rows; ++r) {
		int gy = rows - 1 - r;
		const std::string& row = levelData.map[r];
		for (int gx = 0; gx < static_cast<int>(row.size()); ++gx) {
			char c = row[gx];
			if (c != '.' && c != ' ') {
				tiles[{ gx, gy }] = c;
			}
		}
	}

	camera.setPosition(levelData.playerSpawn + glm::vec2(3.0f, 1.0f));
}

void LevelEditorScene::saveLevelData() {
	if (tiles.empty()) {
		levelData.map = { "...." };
		levelData.saveToFile(levelPath);
		saveFeedbackTimer = 1.5f;
		return;
	}

	int minX = tiles.begin()->first.first;
	int maxX = minX;
	int minY = tiles.begin()->first.second;
	int maxY = minY;

	for (const auto& [coord, ch] : tiles) {
		minX = std::min(minX, coord.first);
		maxX = std::max(maxX, coord.first);
		minY = std::min(minY, coord.second);
		maxY = std::max(maxY, coord.second);
	}

	int width = maxX - minX + 1;
	int height = maxY - minY + 1;

	std::vector<std::string> outMap(height, std::string(width, '.'));
	for (const auto& [coord, ch] : tiles) {
		int col = coord.first - minX;
		int row = maxY - coord.second;
		outMap[row][col] = ch;
	}

	if (minX != 0 || minY != 0) {
		std::map<std::pair<int, int>, char> shifted;
		for (const auto& [coord, ch] : tiles) {
			shifted[{ coord.first - minX, coord.second - minY }] = ch;
		}
		tiles = std::move(shifted);

		float ts = levelData.tileSize;
		levelData.playerSpawn.x -= static_cast<float>(minX) * ts;
		levelData.playerSpawn.y -= static_cast<float>(minY) * ts;
		camera.translate(glm::vec2(-static_cast<float>(minX) * ts, -static_cast<float>(minY) * ts));
	}

	levelData.map = std::move(outMap);
	if (levelData.saveToFile(levelPath)) {
		saveFeedbackTimer = 1.5f;
	}
}

void LevelEditorScene::initUI() {
	titleText = std::make_shared<Text>(this, "Edit: " + levelData.levelName, RESOURCES_PATH "assets/fonts/PixelOperator8-Bold.ttf", 128.0f);
	titleText->setColor(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
	titleText->transform.setScale(glm::vec2(0.16f));
	titleText->init();

	savedText = std::make_shared<Text>(this, "Saved!", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	savedText->setColor(glm::vec4(0.45f, 1.0f, 0.45f, 1.0f));
	savedText->transform.setScale(glm::vec2(0.15f));
	savedText->init();

	saveButton = std::make_shared<Button>(this, "Save", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	saveButton->setCamera(&uiCamera);
	saveButton->init();
	saveButton->setMainColor(glm::vec4(0.6f, 0.95f, 0.6f, 1.0f));
	saveButton->setHoverColor(glm::vec4(0.75f, 1.0f, 0.75f, 1.0f));
	saveButton->setOnClick([this]() { saveLevelData(); });

	playButton = std::make_shared<Button>(this, "Play", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	playButton->setCamera(&uiCamera);
	playButton->init();
	playButton->setOnClick([this]() {
		saveLevelData();
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(std::make_shared<MainScene>(levelPath), 0.5f);
		}
	});

	backButton = std::make_shared<Button>(this, "Back", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	backButton->setCamera(&uiCamera);
	backButton->init();
	backButton->setOnClick([this]() {
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(std::make_shared<LevelSelectScene>(), 0.5f);
		}
	});

	auto makeTab = [this](const std::string& label, BiomeTab tab) {
		auto btn = std::make_shared<Button>(this, label, RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
		btn->setCamera(&uiCamera);
		btn->init();
		btn->setOnClick([this, tab]() {
			activeBiome = tab;
			activeTool = Tool::Block;
			rebuildBiomePalette();
		});
		return btn;
	};

	plainsTabBtn = makeTab("Plains", BiomeTab::Plains);
	desertTabBtn = makeTab("Desert", BiomeTab::Desert);
	goldTabBtn = makeTab("Gold", BiomeTab::Gold);
	snowTabBtn = makeTab("Snow", BiomeTab::Snow);

	eraserBtn = std::make_shared<Button>(this, "Eraser", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	eraserBtn->setCamera(&uiCamera);
	eraserBtn->init();
	eraserBtn->setOnClick([this]() {
		activeTool = Tool::Eraser;
	});

	spawnBtn = std::make_shared<Button>(this, "Spawn", RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", 128.0f);
	spawnBtn->setCamera(&uiCamera);
	spawnBtn->init();
	spawnBtn->setOnClick([this]() {
		activeTool = Tool::Spawn;
	});

	// Fixed UI positions in uiCamera space (position=(0,0), zoom=100)
	float topY = 4.75f;
	glm::vec2 titleOff(titleText->collider.offsetX * 0.16f, titleText->collider.offsetY * 0.16f);
	titleText->transform.setPosition(glm::vec2(-6.2f, topY) - titleOff);

	glm::vec2 savedOff(savedText->collider.offsetX * 0.15f, savedText->collider.offsetY * 0.15f);
	savedText->transform.setPosition(glm::vec2(1.2f, topY) - savedOff);

	saveButton->transform.setPosition(glm::vec2(3.5f, topY));
	saveButton->transform.setScale(glm::vec2(2.0f, 0.8f));

	playButton->transform.setPosition(glm::vec2(5.7f, topY));
	playButton->transform.setScale(glm::vec2(2.0f, 0.8f));

	backButton->transform.setPosition(glm::vec2(7.9f, topY));
	backButton->transform.setScale(glm::vec2(2.0f, 0.8f));

	float tabY = -3.6f;
	glm::vec2 tabScale(2.1f, 0.65f);
	plainsTabBtn->transform.setPosition(glm::vec2(-6.0f, tabY));
	plainsTabBtn->transform.setScale(tabScale);

	desertTabBtn->transform.setPosition(glm::vec2(-3.6f, tabY));
	desertTabBtn->transform.setScale(tabScale);

	goldTabBtn->transform.setPosition(glm::vec2(-1.2f, tabY));
	goldTabBtn->transform.setScale(tabScale);

	snowTabBtn->transform.setPosition(glm::vec2(1.2f, tabY));
	snowTabBtn->transform.setScale(tabScale);

	eraserBtn->transform.setPosition(glm::vec2(3.8f, tabY));
	eraserBtn->transform.setScale(tabScale);

	spawnBtn->transform.setPosition(glm::vec2(6.2f, tabY));
	spawnBtn->transform.setScale(tabScale);
}

void LevelEditorScene::rebuildBiomePalette() {
	std::vector<char> chars;
	switch (activeBiome) {
	case BiomeTab::Plains:
		chars = { 'g', 'd', 's', 'S', '[', '=', ']', '?', '!' };
		break;
	case BiomeTab::Desert:
		chars = { 'a', 'D', 'e', 'E', '<', '-', '>', 'q' };
		break;
	case BiomeTab::Gold:
		chars = { 'G', 'o', 'O', '(', '_', ')', 'Q' };
		break;
	case BiomeTab::Snow:
		chars = { 'n', 'i', 'w', 'W', 'I' };
		break;
	}

	currentPaletteEntries.clear();
	for (char c : chars) {
		currentPaletteEntries.push_back({ c, WorldGenerator::charToBlockId(c) });
	}
	if (!currentPaletteEntries.empty()) {
		selectedBlockChar = currentPaletteEntries[0].mapChar;
	}
}

void LevelEditorScene::updateUILayout() {
	glm::vec4 activeCol(0.55f, 0.85f, 1.0f, 1.0f);
	glm::vec4 normalCol(1.0f, 1.0f, 1.0f, 1.0f);
	plainsTabBtn->setMainColor(activeBiome == BiomeTab::Plains && activeTool == Tool::Block ? activeCol : normalCol);
	desertTabBtn->setMainColor(activeBiome == BiomeTab::Desert && activeTool == Tool::Block ? activeCol : normalCol);
	goldTabBtn->setMainColor(activeBiome == BiomeTab::Gold && activeTool == Tool::Block ? activeCol : normalCol);
	snowTabBtn->setMainColor(activeBiome == BiomeTab::Snow && activeTool == Tool::Block ? activeCol : normalCol);
	eraserBtn->setMainColor(activeTool == Tool::Eraser ? glm::vec4(1.0f, 0.55f, 0.55f, 1.0f) : normalCol);
	spawnBtn->setMainColor(activeTool == Tool::Spawn ? glm::vec4(0.6f, 1.0f, 0.6f, 1.0f) : normalCol);
}

bool LevelEditorScene::isMouseOverUI(const glm::vec2& uiMouse) const {
	if (uiMouse.y > 4.05f) return true;
	if (activeTool == Tool::Block) {
		return uiMouse.y < -3.05f;
	}
	// When blocks are hidden, only the tab bar area is UI
	return uiMouse.y < -3.05f && uiMouse.y > -4.15f;
}

glm::ivec2 LevelEditorScene::worldToGrid(const glm::vec2& worldPos) const {
	float ts = levelData.tileSize;
	return glm::ivec2(
		static_cast<int>(std::floor(worldPos.x / ts + 0.5f)),
		static_cast<int>(std::floor(worldPos.y / ts + 0.5f))
	);
}

std::shared_ptr<Mesh> LevelEditorScene::getOrCreateTileMesh(int blockId) {
	auto it = tileMeshCache.find(blockId);
	if (it != tileMeshCache.end()) return it->second;
	auto m = createTileMesh(blockId, 16, 16);
	tileMeshCache[blockId] = m;
	return m;
}

void LevelEditorScene::update(float dt) {
	if (saveFeedbackTimer > 0.0f) {
		saveFeedbackTimer = std::max(0.0f, saveFeedbackTimer - dt);
	}

	if (Input::isKeyPressed(GLFW_KEY_ESCAPE)) {
		if (sceneManager && !sceneManager->isTransitioning()) {
			sceneManager->transitionTo(std::make_shared<LevelSelectScene>(), 0.5f);
			return;
		}
	}

	float zoomScale = 100.0f / glm::max(0.1f, camera.zoom);
	float panSpeed = 9.0f * zoomScale;
	glm::vec2 panDir(0.0f);
	if (Input::isKeyDown(GLFW_KEY_A) || Input::isKeyDown(GLFW_KEY_LEFT)) panDir.x -= 1.0f;
	if (Input::isKeyDown(GLFW_KEY_D) || Input::isKeyDown(GLFW_KEY_RIGHT)) panDir.x += 1.0f;
	if (Input::isKeyDown(GLFW_KEY_W) || Input::isKeyDown(GLFW_KEY_UP)) panDir.y += 1.0f;
	if (Input::isKeyDown(GLFW_KEY_S) || Input::isKeyDown(GLFW_KEY_DOWN)) panDir.y -= 1.0f;
	if (panDir.x != 0.0f || panDir.y != 0.0f) {
		camera.translate(panDir * panSpeed * dt);
	}

	float scroll = Input::getMouseScrollOffset().y;
	if (scroll != 0.0f) {
		camera.setZoom(glm::clamp(camera.zoom + scroll * 8.0f, 25.0f, 250.0f));
	}

	updateUILayout();

	saveButton->update(dt);
	playButton->update(dt);
	backButton->update(dt);
	plainsTabBtn->update(dt);
	desertTabBtn->update(dt);
	goldTabBtn->update(dt);
	snowTabBtn->update(dt);
	eraserBtn->update(dt);
	spawnBtn->update(dt);

	glm::vec2 uiMouse = Input::getMouseWorldPosition(uiCamera);
	glm::vec2 worldMouse = Input::getMouseWorldPosition(camera);

	// Check bottom palette icon clicks only when Block tool is active
	if (activeTool == Tool::Block && Input::isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT) && !currentPaletteEntries.empty()) {
		float iconY = -4.6f;
		float iconSize = 0.85f;
		float spacing = 1.15f;
		float totalW = static_cast<float>(currentPaletteEntries.size() - 1) * spacing;
		float startX = -totalW * 0.5f;

		for (size_t i = 0; i < currentPaletteEntries.size(); ++i) {
			float ix = startX + static_cast<float>(i) * spacing;
			if (std::abs(uiMouse.x - ix) <= iconSize * 0.55f && std::abs(uiMouse.y - iconY) <= iconSize * 0.55f) {
				selectedBlockChar = currentPaletteEntries[i].mapChar;
				return;
			}
		}
	}

	// Grid drag placement / erasing
	if (!isDragging && !isMouseOverUI(uiMouse)) {
		if (Input::isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
			isDragging = true;
			dragErase = (activeTool == Tool::Eraser);
			dragStartGrid = worldToGrid(worldMouse);
			dragEndGrid = dragStartGrid;
		} else if (Input::isMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT)) {
			isDragging = true;
			dragErase = true;
			dragStartGrid = worldToGrid(worldMouse);
			dragEndGrid = dragStartGrid;
		}
	}

	if (isDragging) {
		dragEndGrid = worldToGrid(worldMouse);

		bool releasedLeft = Input::isMouseButtonReleased(GLFW_MOUSE_BUTTON_LEFT);
		bool releasedRight = Input::isMouseButtonReleased(GLFW_MOUSE_BUTTON_RIGHT);
		if (releasedLeft || releasedRight) {
			if (activeTool == Tool::Spawn && !dragErase) {
				levelData.playerSpawn = glm::vec2(
					static_cast<float>(dragEndGrid.x) * levelData.tileSize,
					static_cast<float>(dragEndGrid.y) * levelData.tileSize
				);
			} else {
				int minX = std::min(dragStartGrid.x, dragEndGrid.x);
				int maxX = std::max(dragStartGrid.x, dragEndGrid.x);
				int minY = std::min(dragStartGrid.y, dragEndGrid.y);
				int maxY = std::max(dragStartGrid.y, dragEndGrid.y);

				for (int y = minY; y <= maxY; ++y) {
					for (int x = minX; x <= maxX; ++x) {
						if (dragErase) {
							tiles.erase({ x, y });
						} else {
							tiles[{ x, y }] = selectedBlockChar;
						}
					}
				}
			}
			isDragging = false;
		}
	}
}

void LevelEditorScene::render(Renderer* renderer) {
	if (!renderer) return;

	float width = static_cast<float>(renderer->getWindow().get_width());
	float height = static_cast<float>(renderer->getWindow().get_height());
	if (width <= 0.0f || height <= 0.0f) return;

	// 1. World pass using scene camera (zoomable & pannable)
	renderer->beginScene(camera.getView(), camera.getProjection(width, height));

	float ts = levelData.tileSize;
	for (const auto& [coord, ch] : tiles) {
		int blockId = WorldGenerator::charToBlockId(ch);
		if (blockId == 0) continue;
		auto mesh = getOrCreateTileMesh(blockId);
		Transform tf;
		tf.setPosition(glm::vec2(static_cast<float>(coord.first) * ts, static_cast<float>(coord.second) * ts));
		tf.setScale(ts);
		renderer->submit(mesh, worldMaterial, tf.getModelMatrix());
	}

	if (playerMesh && playerMaterial) {
		Transform ptf;
		ptf.setPosition(levelData.playerSpawn);
		ptf.setScale(2.0f);
		renderer->submit(playerMesh, playerMaterial, ptf.getModelMatrix());
	}

	// Visible grid lines
	float halfW = (width * 0.5f) / camera.zoom;
	float halfH = (height * 0.5f) / camera.zoom;
	int gridMinX = static_cast<int>(std::floor((camera.position.x - halfW) / ts)) - 1;
	int gridMaxX = static_cast<int>(std::ceil((camera.position.x + halfW) / ts)) + 1;
	int gridMinY = static_cast<int>(std::floor((camera.position.y - halfH) / ts)) - 1;
	int gridMaxY = static_cast<int>(std::ceil((camera.position.y + halfH) / ts)) + 1;
	float spanW = static_cast<float>(gridMaxX - gridMinX) * ts;
	float spanH = static_cast<float>(gridMaxY - gridMinY) * ts;
	float centerGridX = (static_cast<float>(gridMinX + gridMaxX) * 0.5f) * ts;
	float centerGridY = (static_cast<float>(gridMinY + gridMaxY) * 0.5f) * ts;
	float lineThickness = 0.025f * (100.0f / camera.zoom);
	glm::vec4 gridColor(1.0f, 1.0f, 1.0f, 0.16f);

	for (int gx = gridMinX; gx <= gridMaxX; ++gx) {
		Transform ltf;
		ltf.setPosition(glm::vec2((static_cast<float>(gx) - 0.5f) * ts, centerGridY));
		ltf.setScale(glm::vec2(lineThickness, spanH));
		renderer->submit(quadMesh, colorMaterial, ltf.getModelMatrix(), gridColor);
	}
	for (int gy = gridMinY; gy <= gridMaxY; ++gy) {
		Transform ltf;
		ltf.setPosition(glm::vec2(centerGridX, (static_cast<float>(gy) - 0.5f) * ts));
		ltf.setScale(glm::vec2(spanW, lineThickness));
		renderer->submit(quadMesh, colorMaterial, ltf.getModelMatrix(), gridColor);
	}

	glm::vec2 uiMouse = Input::getMouseWorldPosition(uiCamera);
	glm::vec2 worldMouse = Input::getMouseWorldPosition(camera);
	if (isDragging) {
		int minX = std::min(dragStartGrid.x, dragEndGrid.x);
		int maxX = std::max(dragStartGrid.x, dragEndGrid.x);
		int minY = std::min(dragStartGrid.y, dragEndGrid.y);
		int maxY = std::max(dragStartGrid.y, dragEndGrid.y);

		float rectW = static_cast<float>(maxX - minX + 1) * ts;
		float rectH = static_cast<float>(maxY - minY + 1) * ts;
		float rectCX = (static_cast<float>(minX + maxX) * 0.5f) * ts;
		float rectCY = (static_cast<float>(minY + maxY) * 0.5f) * ts;

		Transform ptf;
		ptf.setPosition(glm::vec2(rectCX, rectCY));
		ptf.setScale(glm::vec2(rectW, rectH));
		glm::vec4 previewCol = dragErase ? glm::vec4(1.0f, 0.25f, 0.25f, 0.4f) : glm::vec4(0.3f, 0.95f, 0.4f, 0.4f);
		renderer->submit(quadMesh, colorMaterial, ptf.getModelMatrix(), previewCol);
	} else if (!isMouseOverUI(uiMouse)) {
		glm::ivec2 hover = worldToGrid(worldMouse);
		Transform htf;
		htf.setPosition(glm::vec2(static_cast<float>(hover.x) * ts, static_cast<float>(hover.y) * ts));
		htf.setScale(glm::vec2(ts));
		renderer->submit(quadMesh, colorMaterial, htf.getModelMatrix(), glm::vec4(1.0f, 1.0f, 1.0f, 0.22f));
	}

	renderer->render();

	// 2. UI pass using fixed uiCamera (unaffected by world camera pan/zoom)
	glClear(GL_DEPTH_BUFFER_BIT);
	renderer->beginScene(uiCamera.getView(), uiCamera.getProjection(width, height));

	titleText->render(renderer);
	if (saveFeedbackTimer > 0.0f) {
		savedText->render(renderer);
	}
	saveButton->render(renderer);
	playButton->render(renderer);
	backButton->render(renderer);

	plainsTabBtn->render(renderer);
	desertTabBtn->render(renderer);
	goldTabBtn->render(renderer);
	snowTabBtn->render(renderer);
	eraserBtn->render(renderer);
	spawnBtn->render(renderer);

	if (activeTool == Tool::Block && !currentPaletteEntries.empty()) {
		float iconY = -4.6f;
		float iconSize = 0.82f;
		float spacing = 1.15f;
		float totalW = static_cast<float>(currentPaletteEntries.size() - 1) * spacing;
		float startX = -totalW * 0.5f;

		for (size_t i = 0; i < currentPaletteEntries.size(); ++i) {
			float ix = startX + static_cast<float>(i) * spacing;
			bool isSelected = (currentPaletteEntries[i].mapChar == selectedBlockChar);

			Transform iconTf;
			iconTf.setPosition(glm::vec2(ix, iconY));
			iconTf.setScale(glm::vec2(iconSize));
			renderer->submit(getOrCreateTileMesh(currentPaletteEntries[i].blockId), worldMaterial, iconTf.getModelMatrix());

			Transform slotBgTf;
			slotBgTf.setPosition(glm::vec2(ix, iconY));
			slotBgTf.setScale(glm::vec2(iconSize * (isSelected ? 1.24f : 1.1f)));
			glm::vec4 slotColor = isSelected ? glm::vec4(1.0f, 0.85f, 0.25f, 1.0f) : glm::vec4(0.22f, 0.25f, 0.32f, 1.0f);
			renderer->submit(quadMesh, colorMaterial, slotBgTf.getModelMatrix(), slotColor);
		}
	}

	// Bar backgrounds submitted last so foreground controls win the depth test
	Transform topBarTf;
	topBarTf.setPosition(glm::vec2(0.0f, 4.75f));
	topBarTf.setScale(glm::vec2(22.0f, 1.35f));
	renderer->submit(quadMesh, colorMaterial, topBarTf.getModelMatrix(), glm::vec4(0.08f, 0.1f, 0.14f, 0.88f));

	Transform botBarTf;
	if (activeTool == Tool::Block) {
		botBarTf.setPosition(glm::vec2(0.0f, -4.25f));
		botBarTf.setScale(glm::vec2(22.0f, 2.35f));
	} else {
		botBarTf.setPosition(glm::vec2(0.0f, -3.6f));
		botBarTf.setScale(glm::vec2(22.0f, 1.05f));
	}
	renderer->submit(quadMesh, colorMaterial, botBarTf.getModelMatrix(), glm::vec4(0.08f, 0.1f, 0.14f, 0.88f));

	renderer->render();
}
