#pragma once

#include <memory>
#include <glm/vec2.hpp>

class Scene;
class Renderer;
class Mesh;
class Material;

class SceneManager {
public:
    enum class TransitionState {
        None,
        Panning,
        FadingOut,
        FadingIn
    };

    SceneManager() = default;
    ~SceneManager() = default;

    void setScene(std::shared_ptr<Scene> scene);
    void transitionTo(std::shared_ptr<Scene> nextScene,
                      float fadeDuration = 0.5f,
                      const glm::vec2& cameraPanVelocity = glm::vec2(0.0f),
                      float panLeadDuration = 0.0f);

    bool isTransitioning() const { return transitionState != TransitionState::None; }
    std::shared_ptr<Scene> getCurrentScene() const { return currentScene; }

    void update(float dt);
    void render(Renderer* renderer);
    void clear();

private:
    void ensureFadeResources();

    std::shared_ptr<Scene> currentScene;
    std::shared_ptr<Scene> pendingScene;

    TransitionState transitionState = TransitionState::None;
    float fadeAlpha = 0.0f;
    float fadeDuration = 0.5f;
    float panLeadRemaining = 0.0f;
    glm::vec2 panVelocity{ 0.0f, 0.0f };

    std::shared_ptr<Mesh> fadeMesh;
    std::shared_ptr<Material> fadeMaterial;
};
