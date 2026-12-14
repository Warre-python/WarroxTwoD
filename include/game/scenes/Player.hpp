#pragma once

#include "engine/GameObject.hpp"
#include "engine/SpriteAnimation.hpp"
#include "engine/TileMesh.hpp"
#include "engine/Renderer.hpp"
#include "engine/AssetManager.hpp"
#include "engine/Input.hpp"
#include "engine/Settings.hpp"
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
    float mass = 50.0f;
    float moveForce = 1000.0f;
    float damping = 5.0f;
    float airDamping = 5.0f;
    float gravity = -9.81f;
    float jumpVelocity = 7.0f;
    bool isGrounded = false;
    bool isJumping = false;

    bool flipped = false;
    bool lastFlipped = false;
    bool movementEnabled = true;

public:
    // Aangepaste constructor die optioneel een Scene* meekrijgt
    Player(Scene* parentScene)
        : GameObject(nullptr, nullptr, parentScene) {
        
    }

    void play(const std::string& name) {
        if (currentAnim == name) return;
        if (animations.find(name) != animations.end()) {
            currentAnim = name;
        }
    }

    void setMovementEnabled(bool enabled) { movementEnabled = enabled; }
    bool isMovementEnabled() const { return movementEnabled; }

    void applyForce(const glm::vec2& f) {
        force += f;
    }

    void init() override {
        AssetManager::GetInstance().addTexture("knight", RESOURCES_PATH "assets/sprites/knight.png");
        auto shader = AssetManager::GetInstance().getShader("default");
        auto texture = AssetManager::GetInstance().getTexture("knight");
        material = std::make_shared<Material>(shader, texture);


        int frame = animations.at(currentAnim).getCurrentFrame();
        mesh = createTileMesh(frame, 8, 8);
        lastFrame = frame;

        collider.offsetX = 0;
        collider.offsetY = -0.1;
        collider.halfWidth = 0.24;
        collider.halfHeight = 0.25;


        transform.setScale(glm::vec2(2.0f, 2.0f));
    }

    void update(float dt) override {
        if (!movementEnabled) {
            play("idle");
            SpriteAnimation& active = animations.at(currentAnim);
            active.update(dt);

            int frame = active.getCurrentFrame();
            if ((frame != lastFrame || flipped != lastFlipped) && mesh) {
                updateTileMeshUVs(*mesh, frame, 8, 8, flipped);
                lastFrame = frame;
                lastFlipped = flipped;
            }
            return;
        }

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
        if ((Input::isKeyDown(GLFW_KEY_SPACE) || Input::isKeyDown(GLFW_KEY_W)) && isGrounded) {
            velocity.y = jumpVelocity;
            isGrounded = false;
            isJumping = true;
        }

        if (isJumping && (Input::isKeyReleased(GLFW_KEY_SPACE) || Input::isKeyReleased(GLFW_KEY_W))) {
            if (velocity.y > 0) {
                velocity.y *= 0.4f;
            }
        }

        isGrounded = false;

        // Als er geen scene gekoppeld is, slaan we de botsingen even over om crashes te voorkomen
        if (parentScene) {
            // Haal de lijst met objecten eenmalig op voor deze frame
            const auto& objects = parentScene->getGameObjects();

            auto getScaledAABB = [](const GameObject& obj) -> AABB {
                return {
                    obj.collider.halfWidth * obj.transform.scale.x,
                    obj.collider.halfHeight * obj.transform.scale.y,
                    obj.collider.offsetX * obj.transform.scale.x,
                    obj.collider.offsetY * obj.transform.scale.y
                };
            };

            AABB playerBox = getScaledAABB(*this);
            constexpr float skin = 0.001f;

            // --- X-AS COLLISION ---
            transform.position.x += velocity.x * dt;
            AABB xQueryBox = playerBox;
            xQueryBox.halfHeight -= skin;
            for (const auto& object : objects) {
                if (object.get() == this) continue;

                AABB otherBox = getScaledAABB(*object);
                if (AABB::checkCollision(xQueryBox, transform.position.x, transform.position.y,
                    otherBox, object->transform.position.x, object->transform.position.y)) {

                    if (velocity.x > 0) {
                        float blockLeft = object->transform.position.x + otherBox.offsetX - otherBox.halfWidth;
                        transform.position.x = blockLeft - playerBox.offsetX - playerBox.halfWidth;
                    }
                    else if (velocity.x < 0) {
                        float blockRight = object->transform.position.x + otherBox.offsetX + otherBox.halfWidth;
                        transform.position.x = blockRight - playerBox.offsetX + playerBox.halfWidth;
                    }
                    velocity.x = 0.0f;
                }
            }

            // --- Y-AS COLLISION ---
            transform.position.y += velocity.y * dt;
            AABB yQueryBox = playerBox;
            yQueryBox.halfWidth -= skin;
            for (const auto& object : objects) {
                if (object.get() == this) continue;

                AABB otherBox = getScaledAABB(*object);
                if (AABB::checkCollision(yQueryBox, transform.position.x, transform.position.y,
                    otherBox, object->transform.position.x, object->transform.position.y)) {

                    if (velocity.y < 0) {
                        float objectTop = object->transform.position.y + otherBox.offsetY + otherBox.halfHeight;
                        transform.position.y = objectTop + playerBox.halfHeight - playerBox.offsetY;
                        velocity.y = 0.0f;
                        isGrounded = true;
                    }
                    else if (velocity.y > 0) {
                        float objectBottom = object->transform.position.y + otherBox.offsetY - otherBox.halfHeight;
                        transform.position.y = objectBottom - playerBox.halfHeight - playerBox.offsetY;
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

        

        // 6. Reset forces
        force = glm::vec2(0.0f);

        // Animatie logica
        if (glm::length(velocity) > 1.0f) {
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

		if (Settings::debug_mode) {
			// Debug output for player state
			debugInfo();
		}
	}
	void debugInfo() {
		std::cout << "Player Position: (" << transform.position.x << ", " << transform.position.y << ")"
			<< " | Velocity: (" << velocity.x << ", " << velocity.y << ")"
			<< " | Grounded: " << (isGrounded ? "Yes" : "No")
			<< std::endl;
	}
    
};