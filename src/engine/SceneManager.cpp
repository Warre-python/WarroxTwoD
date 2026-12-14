#include "engine/SceneManager.hpp"
#include "engine/Scene.hpp"
#include "engine/Renderer.hpp"
#include "engine/Mesh.hpp"
#include "engine/Material.hpp"
#include "engine/AssetManager.hpp"
#include <algorithm>
#include <vector>

void SceneManager::setScene(std::shared_ptr<Scene> scene) {
    pendingScene.reset();
    transitionState = TransitionState::None;
    fadeAlpha = 0.0f;
    panLeadRemaining = 0.0f;
    panVelocity = glm::vec2(0.0f);

    currentScene = std::move(scene);
    if (currentScene) {
        currentScene->setSceneManager(this);
        currentScene->init();
    }
}

void SceneManager::transitionTo(std::shared_ptr<Scene> nextScene,
                                float duration,
                                const glm::vec2& cameraPanVelocity,
                                float panLeadDuration) {
    if (!nextScene) return;

    if (!currentScene) {
        setScene(std::move(nextScene));
        return;
    }

    pendingScene = std::move(nextScene);
    fadeDuration = std::max(0.01f, duration);
    panVelocity = cameraPanVelocity;
    panLeadRemaining = std::max(0.0f, panLeadDuration);
    fadeAlpha = 0.0f;
    transitionState = (panLeadRemaining > 0.0f) ? TransitionState::Panning : TransitionState::FadingOut;
}

void SceneManager::update(float dt) {
    if (currentScene) {
        currentScene->update(dt);
    }

    switch (transitionState) {
    case TransitionState::None:
        break;

    case TransitionState::Panning:
        if (currentScene) {
            currentScene->camera.translate(panVelocity * dt);
        }
        panLeadRemaining -= dt;
        if (panLeadRemaining <= 0.0f) {
            transitionState = TransitionState::FadingOut;
        }
        break;

    case TransitionState::FadingOut:
        if (currentScene && (panVelocity.x != 0.0f || panVelocity.y != 0.0f)) {
            currentScene->camera.translate(panVelocity * dt);
        }
        fadeAlpha += dt / fadeDuration;
        if (fadeAlpha >= 1.0f) {
            fadeAlpha = 1.0f;
            currentScene = std::move(pendingScene);
            pendingScene.reset();
            panVelocity = glm::vec2(0.0f);
            if (currentScene) {
                currentScene->setSceneManager(this);
                currentScene->init();
            }
            transitionState = TransitionState::FadingIn;
        }
        break;

    case TransitionState::FadingIn:
        fadeAlpha -= dt / fadeDuration;
        if (fadeAlpha <= 0.0f) {
            fadeAlpha = 0.0f;
            transitionState = TransitionState::None;
        }
        break;
    }
}

void SceneManager::render(Renderer* renderer) {
    if (!renderer) return;

    if (currentScene) {
        currentScene->render(renderer);
    }

    if (fadeAlpha > 0.0f) {
        ensureFadeResources();
        if (fadeMesh && fadeMaterial) {
            renderer->renderOverlay(fadeMesh, fadeMaterial, glm::vec4(0.0f, 0.0f, 0.0f, fadeAlpha));
        }
    }
}

void SceneManager::clear() {
    currentScene.reset();
    pendingScene.reset();
    fadeMesh.reset();
    fadeMaterial.reset();
    transitionState = TransitionState::None;
    fadeAlpha = 0.0f;
}

void SceneManager::ensureFadeResources() {
    if (!fadeMesh) {
        std::vector<float> vertices = {
            -1.0f,  1.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f,
             1.0f, -1.0f, 1.0f, 0.0f,
             1.0f,  1.0f, 1.0f, 1.0f
        };
        std::vector<unsigned int> indices = {
            0, 1, 2,
            0, 2, 3
        };
        fadeMesh = std::make_shared<Mesh>();
        fadeMesh->setupMeshNoTexture(vertices, indices);
    }

    if (!fadeMaterial) {
        auto& assets = AssetManager::GetInstance();
        auto shader = assets.getShader("color");
        if (!shader) {
            assets.addShader("color", RESOURCES_PATH "shaders/color.glsl");
            shader = assets.getShader("color");
        }
        fadeMaterial = std::make_shared<Material>(shader, nullptr);
    }
}
