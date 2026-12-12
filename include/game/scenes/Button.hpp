#include "engine/GameObject.hpp"

#include "engine/Input.hpp"
#include "engine/AssetManager.hpp"
#include <iostream>
class Button : public GameObject {
public:
    Button(Scene* scene = nullptr) : GameObject(nullptr, nullptr, scene) {}
    ~Button() = default;

	void init() override {

		auto shader = AssetManager::GetInstance().getShader("color");
		if (!shader) {
			AssetManager::GetInstance().addShader("color", RESOURCES_PATH "shaders/color.glsl");
			shader = AssetManager::GetInstance().getShader("color");
		}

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

		// Handle button state changes based on input (hover, click, etc.)
		if (!parentScene) return;

		if (Input::isMouseOver(collider, transform, parentScene->camera)) {
			isHovered = true;
			if (Input::isMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT)) {
				isPressed = true;
			}
		} else {
			isHovered = false;
			
		}
		if (Input::isMouseButtonReleased(GLFW_MOUSE_BUTTON_LEFT)) {
			isPressed = false;
		}

	}

	void render(Renderer* renderer) override {
		if (!material || !mesh) return;
		// Set color based on button state
		glm::vec4 color = isPressed ? glm::vec4(1.0f, 0.0f, 1.0f, 1.0f) : (isHovered ? glm::vec4(0.0f, 1.0f, 0.0f, 1.0f) : glm::vec4(1.0f));
		// Render the mesh with the color
		renderer->submit(mesh, material, transform.getModelMatrix(), color);
	}
    

private:
    bool isHovered = false;
    bool isPressed = false;
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Material> material;
};