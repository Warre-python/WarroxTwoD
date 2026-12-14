#pragma once

#include "engine/Scene.hpp"
#include <memory>
#include <string>
#include <vector>

class Button;
class Text;
class Mesh;
class Material;

class LevelSelectScene : public Scene {
public:
	LevelSelectScene() = default;
	~LevelSelectScene() = default;

	void init() override;
	void update(float dt) override;
	void render(Renderer* renderer) override;

private:
	enum class ModalMode {
		None,
		ConfirmDelete,
		CreateLevel
	};

	struct LevelRow {
		std::string filepath;
		std::string displayName;
		std::shared_ptr<Button> playButton;
		std::shared_ptr<Button> menuButton;
	};

	void rebuildLevelList();
	void initModals();
	void openDeleteModal(const std::string& filepath, const std::string& displayName);
	void openCreateModal();
	void confirmCreateLevel();
	bool isMouseOverDropdown(const glm::vec2& worldMouse) const;

	ModalMode modalMode = ModalMode::None;
	std::string pendingDeletePath;
	std::string newLevelName = "My Level";
	float cursorBlinkTimer = 0.0f;
	bool needsRebuild = false;

	std::vector<LevelRow> levelRows;
	int openDropdownIndex = -1;
	std::shared_ptr<Button> dropdownEditButton;
	std::shared_ptr<Button> dropdownDeleteButton;

	std::shared_ptr<Mesh> backdropMesh;
	std::shared_ptr<Material> backdropMaterial;
	std::shared_ptr<Mesh> boxMesh;
	std::shared_ptr<Material> boxMaterial;

	// Delete modal UI
	std::shared_ptr<Text> deleteTitle;
	std::shared_ptr<Text> deleteSubtitle;
	std::shared_ptr<Button> confirmDeleteButton;
	std::shared_ptr<Button> cancelDeleteButton;

	// Create modal UI
	std::shared_ptr<Text> createTitle;
	std::shared_ptr<Text> createInputText;
	std::shared_ptr<Button> confirmCreateButton;
	std::shared_ptr<Button> cancelCreateButton;
};
