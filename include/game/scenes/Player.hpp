#pragma once

#include "engine/GameObject.hpp"
#include "engine/SpriteAnimation.hpp"
#include "engine/TileMesh.hpp"
#include "engine/Renderer.hpp"
#include "engine/AssetManager.hpp"
#include <unordered_map>
#include <string>

class Player : public GameObject {
private:
    std::unordered_map<std::string, SpriteAnimation> animations = {
        { "idle",  { 1,  4,  0.15f, true  } },
        { "run",   { 17, 32, 0.10f, true  } },
        { "roll",  { 49, 56, 0.08f, false } },
        { "hit",   { 57, 60, 0.06f, false } },
        { "death", { 65, 68, 0.06f, false } }
    };

    std::string currentAnim = "idle"; // Track active animation
    int lastFrame = -1;

public:
    Player()
        : GameObject(nullptr, nullptr) {
    }

    // Call this to switch animations (e.g., player.play("run"))
    void play(const std::string& name) {
        if (currentAnim == name) return; // Don't restart if already playing

        if (animations.find(name) != animations.end()) {
            currentAnim = name;
            // Optional: animations.at(currentAnim).reset(); // If your class has a reset() method
        }
    }

    void init() override {
        AssetManager::GetInstance().addTexture("knight", RESOURCES_PATH "assets/sprites/knight.png");
        auto shader = AssetManager::GetInstance().getShader("default");
        auto texture = AssetManager::GetInstance().getTexture("knight");
        material = std::make_shared<Material>(shader, texture);

        transform.setScale(200.0f);
        transform.setPosition(glm::vec2(300, 0));

        // Build initial mesh using the active animation
        int frame = animations.at(currentAnim).getCurrentFrame();
        mesh = createTileMesh(frame, 8, 8);
        lastFrame = frame;
    }

    void update(float dt) override {
        // Grab reference to the active animation
        SpriteAnimation& active = animations.at(currentAnim);
        active.update(dt);

        // Only update UVs when the animation frame changes
        int frame = active.getCurrentFrame();
        if (frame != lastFrame && mesh) {
            updateTileMeshUVs(*mesh, frame, 8, 8);
            lastFrame = frame;
        }
    }

    void render(Renderer* renderer) override {
        if (mesh && material) {
            renderer->submit(mesh, material, transform.getModelMatrix());
        }
    }
};
