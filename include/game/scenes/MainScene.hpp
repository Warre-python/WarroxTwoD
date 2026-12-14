#pragma once

#include "engine/Scene.hpp"
#include <glm/glm.hpp>
#include <memory>
#include <string>

class Button;
class Text;
class Mesh;
class Material;

class MainScene : public Scene {
public:
    explicit MainScene(std::string levelPath = RESOURCES_PATH "levels/mainlevel.json");
    ~MainScene() = default;

    glm::vec2 lastPosition = glm::vec2(0.0f);

    void init() override;
    void update(float dt) override;
    void render(Renderer* renderer) override;

private:
    void initPauseMenu();
    void updatePauseMenuLayout();

    std::string levelPath;
    bool isPaused = false;

    std::shared_ptr<Text> pauseTitle;
    std::shared_ptr<Button> resumeButton;
    std::shared_ptr<Button> mainMenuButton;
    std::shared_ptr<Mesh> pauseBackdropMesh;
    std::shared_ptr<Material> pauseBackdropMaterial;
};
