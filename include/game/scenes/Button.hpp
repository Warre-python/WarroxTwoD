#pragma once
#include "engine/GameObject.hpp"

#include "engine/Input.hpp"
#include "engine/AssetManager.hpp"
#include <algorithm>
#include <functional>
#include <iostream>
#include "engine/Text.hpp"

class Button : public GameObject {
public:
	Button(Scene* scene = nullptr, std::string textContent = "Button", std::string font = RESOURCES_PATH "assets/fonts/PixelOperator8.ttf", float size = 32.0f) : GameObject(nullptr, nullptr, scene) {
		text->setText(textContent);
		text->setFont(font, size);
	}	
    ~Button() = default;

	void init() override {

		auto shader = AssetManager::GetInstance().getShader("color");
		if (!shader) {
			AssetManager::GetInstance().addShader("color", RESOURCES_PATH "shaders/color.glsl");
			shader = AssetManager::GetInstance().getShader("color");
		}
		text->transform.setPosition(transform.position);
		text->setColor(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
		text->transform.setScale(glm::vec2(0.2f, 0.2f));
		text->init();

		material = std::make_shared<Material>(shader, nullptr);

		std::vector<float> vertices = {
			// positions + texcoords
			-0.5f,  0.5f, 0.0f, 1.0f,  // Top-Left
			-0.5f, -0.5f, 0.0f, 0.0f,  // Bottom-Left
			 0.5f, -0.5f, 1.0f, 0.0f,  // Bottom-Right
			 0.5f,  0.5f, 1.0f, 1.0f,  // Top-Right
		};

        std::vector<unsigned int> indices = {
            0, 1, 2,
            0, 2, 3
        };

		mesh = std::make_shared<Mesh>();
		mesh->setupMesh(vertices, indices);
	}

	void update(float dt) override {
		float fitScale = baseTextScale;
		if (text->collider.halfWidth > 0.0f) {
			fitScale = std::min(fitScale, (transform.scale.x * 0.85f) / (text->collider.halfWidth * 2.0f));
		}
		if (text->collider.halfHeight > 0.0f) {
			fitScale = std::min(fitScale, (transform.scale.y * 0.70f) / (text->collider.halfHeight * 2.0f));
		}
		text->transform.setScale(glm::vec2(fitScale, fitScale));

		glm::vec2 textCenterOffset(
			text->collider.offsetX * text->transform.scale.x,
			text->collider.offsetY * text->transform.scale.y
		);
		text->transform.setPosition(transform.position - textCenterOffset);
		// Handle button state changes based on input (hover, click, etc.)
		Camera* activeCam = overrideCamera ? overrideCamera : (parentScene ? &parentScene->camera : nullptr);
		if (!activeCam) return;

		if (Input::isMouseOver(collider, transform, *activeCam)) {
			isHovered = true;
			if (Input::isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
				isPressed = true;
			}
		} else {
			isHovered = false;
			
		}
		if (Input::isMouseButtonReleased(GLFW_MOUSE_BUTTON_LEFT)) {
			bool shouldTrigger = isPressed && isHovered && onClick;
			isPressed = false;
			if (shouldTrigger) {
				onClick();
			}
		}

		text->update(dt);

	}

	void render(Renderer* renderer) override {

		text->render(renderer);

		if (!material || !mesh) return;
		// Set color based on button state
		glm::vec4 color = isPressed ? clickColor : (isHovered ? hoverColor : mainColor);
		// Render the mesh with the color
		renderer->submit(mesh, material, transform.getModelMatrix(), color);

		
	}

	void setMainColor(glm::vec4 color) { mainColor = color; }
	void setHoverColor(glm::vec4 color) { hoverColor = color; }
	void setClickColor(glm::vec4 color) { clickColor = color; }
	void setOnClick(std::function<void()> callback) { onClick = std::move(callback); }
	void setText(const std::string& newText) { text->setText(newText); }
	void setBaseTextScale(float scale) { baseTextScale = scale; }
	void setCamera(Camera* cam) { overrideCamera = cam; }
	bool getIsHovered() const { return isHovered; }
    

private:
    bool isHovered = false;
    bool isPressed = false;
    float baseTextScale = 0.2f;
    Camera* overrideCamera = nullptr;
    std::function<void()> onClick;
	glm::vec4 mainColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	glm::vec4 hoverColor = glm::vec4(0.8f, 0.8f, 0.8f, 1.0f);
	glm::vec4 clickColor = glm::vec4(0.6f, 0.6f, 0.6f, 1.0f);
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Material> material;

	std::shared_ptr<Text> text = std::make_shared<Text>(nullptr, "Hello, World!");
};