#pragma once

#include "engine/GameObject.hpp"
#include "engine/SpriteAnimation.hpp"
#include "engine/TileMesh.hpp"
#include "engine/Renderer.hpp"
#include "engine/AssetManager.hpp"
#include <unordered_map>
#include <string>
#include <iostream>

class Player : public GameObject {
private:
    std::unordered_map<std::string, SpriteAnimation> animations = {
        { "idle",  { 1,  4,  0.15f, true  } },
        { "run",   { 17, 32, 0.10f, true  } },
        { "roll",  { 49, 56, 0.08f, false } },
        { "hit",   { 57, 60, 0.06f, false } },
        { "death", { 65, 68, 0.06f, false } }
    };

    std::string currentAnim = "idle";
    int lastFrame = -1;

    glm::vec2 velocity = glm::vec2(0.0f);
    glm::vec2 force = glm::vec2(0.0f);
    float mass = 1.0f;
    float moveForce = 2500.0f;
    float damping = 5.0f;
    float airDamping = 3.0f;
    float gravity = -981.0f;
    float jumpVelocity = 550.0f;
    bool isGrounded = false;
    bool isJumping = false;

    bool flipped = false;
    bool lastFlipped = false;

public:
    // Aangepaste constructor die optioneel een Scene* meekrijgt
    Player(std::shared_ptr<Scene> parentScene)
        : GameObject(nullptr, nullptr, parentScene) {
        
    }

    void play(const std::string& name) {
        if (currentAnim == name) return;
        if (animations.find(name) != animations.end()) {
            currentAnim = name;
        }
    }

    void applyForce(const glm::vec2& f) {
        force += f;
    }

    void init() override {
        AssetManager::GetInstance().addTexture("knight", RESOURCES_PATH "assets/sprites/knight.png");
        auto shader = AssetManager::GetInstance().getShader("default");
        auto texture = AssetManager::GetInstance().getTexture("knight");
        material = std::make_shared<Material>(shader, texture);

        transform.setScale(200.0f);
        transform.setPosition(glm::vec2(200, 100));

        int frame = animations.at(currentAnim).getCurrentFrame();
        mesh = createTileMesh(frame, 8, 8);
        lastFrame = frame;

        collider.offsetX = 0;
        collider.offsetY = -0.1;
        collider.halfWidth = 0.25;
        collider.halfHeight = 0.25;
    }

    void update(float dt) override {
        // 1. Apply gravity force downward
        applyForce(glm::vec2(0.0f, gravity * mass));

        // 2. Horizontal movement input
        if (Input::isKeyDown(GLFW_KEY_A)) {
            applyForce(glm::vec2(-moveForce, 0.0f));
            flipped = true;
        }
        if (Input::isKeyDown(GLFW_KEY_D)) {
            applyForce(glm::vec2(moveForce, 0.0f));
            flipped = false;
        }

        // 3. Jump input
        if (Input::isKeyDown(GLFW_KEY_SPACE) && isGrounded) {
            velocity.y = jumpVelocity;
            isGrounded = false;
            isJumping = true;
        }

        if (isJumping && Input::isKeyReleased(GLFW_KEY_SPACE)) {
            if (velocity.y > 0) {
                velocity.y *= 0.4f;
            }
        }

        isGrounded = false;

        // Als er geen scene gekoppeld is, slaan we de botsingen even over om crashes te voorkomen
        if (parentScene) {
            // Haal de lijst met objecten eenmalig op voor deze frame
            const auto& objects = parentScene->getGameObjects();

            // --- X-AS COLLISION ---
            transform.position.x += velocity.x * dt;
            for (const auto& object : objects) {
                if (object.get() == this) continue;

                if (AABB::checkCollision(this->collider, transform.position.x, transform.position.y,
                    object->collider, object->transform.position.x, object->transform.position.y)) {

                    if (velocity.x > 0) {
                        float playerRight = transform.position.x + collider.offsetX + collider.halfWidth;
                        float blockLeft = object->transform.position.x + object->collider.offsetX - object->collider.halfWidth;
                        transform.position.x -= (playerRight - blockLeft);
                    }
                    else if (velocity.x < 0) {
                        float playerLeft = transform.position.x + collider.offsetX - collider.halfWidth;
                        float blockRight = object->transform.position.x + object->collider.offsetX + object->collider.halfWidth;
                        transform.position.x += (blockRight - playerLeft);
                    }
                    velocity.x = 0.0f;
                }
            }

            // --- Y-AS COLLISION ---
            transform.position.y += velocity.y * dt;
            for (const auto& object : objects) {
                if (object.get() == this) continue;

                if (AABB::checkCollision(this->collider, transform.position.x, transform.position.y,
                    object->collider, object->transform.position.x, object->transform.position.y)) {

                    if (velocity.y < 0) {
                        float playerBottom = transform.position.y + collider.offsetY - collider.halfHeight;
                        float objectTop = object->transform.position.y + object->collider.offsetY + object->collider.halfHeight;
                        transform.position.y += (objectTop - playerBottom);
                        velocity.y = 0.0f;
                        isGrounded = true;
                    }
                    else if (velocity.y > 0) {
                        float playerTop = transform.position.y + collider.offsetY + collider.halfHeight;
                        float objectBottom = object->transform.position.y + object->collider.offsetY - object->collider.halfHeight;
                        transform.position.y -= (playerTop - objectBottom);
                        velocity.y = 0.0f;
                    }
                }
            }
        }

        // 4. Integrate velocity & position (als je transform.position hierboven al aanpast via collisies, 
        // pas dan op dat je transform.translate niet dubbel toepast, of doe de integratie vóór de collisies).
        glm::vec2 acceleration = force / mass;
        velocity += acceleration * dt;

        // 4b. Damping / wrijving
        if (isGrounded) {
            if (isJumping) isJumping = false;
            velocity.x -= velocity.x * damping * dt;
        }
        else {
            velocity.x -= velocity.x * airDamping * dt;
        }

        // 5. Vloer fallback grens
        if (transform.position.y <= 100.0f) {
            transform.setPosition(glm::vec2(transform.position.x, 100.0f));
            velocity.y = 0.0f;
            isGrounded = true;
        }

        // 6. Reset forces
        force = glm::vec2(0.0f);

        // Animatie logica
        if (glm::length(velocity) > 10.0f) {
            play("run");
        }
        else if (isJumping) {
            play("run");
        }
        else {
            play("idle");
        }

        SpriteAnimation& active = animations.at(currentAnim);
        active.update(dt);

        int frame = active.getCurrentFrame();
        if ((frame != lastFrame || flipped != lastFlipped) && mesh) {
            updateTileMeshUVs(*mesh, frame, 8, 8, flipped);
            lastFrame = frame;
            lastFlipped = flipped;
        }

        std::cout << "position: " << transform.position.x << ", " << transform.position.y << std::endl;
        
    }
};