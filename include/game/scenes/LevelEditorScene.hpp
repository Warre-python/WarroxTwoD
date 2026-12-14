#pragma once

#include "engine/Scene.hpp"
#include "engine/Camera.hpp"
#include "game/scenes/Level.hpp"
#include <glm/glm.hpp>
#include <map>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Button;
class Text;
class Mesh;
class Material;

class LevelEditorScene : public Scene {
public:
	explicit LevelEditorScene(std::string levelPath);
	~LevelEditorScene() = default;

	void init() override;
	void update(float dt) override;
	void render(Renderer* renderer) override;

private:
	enum class Tool {
		Block,
		Eraser,
		Spawn
	};

	enum class BiomeTab {
		Plains,
		Desert,
		Gold,
		Snow
	};

	struct PaletteEntry {
		char mapChar;
		int blockId;
	};

	void loadLevelData();
	void saveLevelData();
	void initUI();
	void rebuildBiomePalette();
	void updateUILayout();
	bool isMouseOverUI(const glm::vec2& uiMouse) const;
	glm::ivec2 worldToGrid(const glm::vec2& worldPos) const;
	std::shared_ptr<Mesh> getOrCreateTileMesh(int blockId);

	Camera uiCamera;
	std::string levelPath;
	Level levelData;
	std::map<std::pair<int, int>, char> tiles;
	std::unordered_map<int, std::shared_ptr<Mesh>> tileMeshCache;

	Tool activeTool = Tool::Block;
	BiomeTab activeBiome = BiomeTab::Plains;
	char selectedBlockChar = 'g';

	bool isDragging = false;
	bool dragErase = false;
	glm::ivec2 dragStartGrid{ 0, 0 };
	glm::ivec2 dragEndGrid{ 0, 0 };

	float saveFeedbackTimer = 0.0f;

	std::shared_ptr<Material> worldMaterial;
	std::shared_ptr<Material> colorMaterial;
	std::shared_ptr<Material> playerMaterial;
	std::shared_ptr<Mesh> quadMesh;
	std::shared_ptr<Mesh> playerMesh;

	// Top bar UI
	std::shared_ptr<Text> titleText;
	std::shared_ptr<Text> savedText;
	std::shared_ptr<Button> saveButton;
	std::shared_ptr<Button> playButton;
	std::shared_ptr<Button> backButton;

	// Bottom palette UI
	std::shared_ptr<Button> plainsTabBtn;
	std::shared_ptr<Button> desertTabBtn;
	std::shared_ptr<Button> goldTabBtn;
	std::shared_ptr<Button> snowTabBtn;
	std::shared_ptr<Button> eraserBtn;
	std::shared_ptr<Button> spawnBtn;

	std::vector<PaletteEntry> currentPaletteEntries;
};
