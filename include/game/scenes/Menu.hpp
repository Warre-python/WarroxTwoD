#include "engine/Scene.hpp"
#include "game/scenes/Button.hpp"
#include "engine/Input.hpp"

class Menu : public Scene {
public:
	Menu() = default;

	~Menu() = default;

	void init() override {
		auto button = std::make_shared<Button>(this);
		addObject(button);
		button->transform.setPosition(glm::vec2(0.0f, 0.0f));

		auto button2 = std::make_shared<Button>(this);
		addObject(button2);
		button2->transform.setPosition(glm::vec2(2.0f, 0.0f));
		camera.setPosition(glm::vec2(0.0f, 0.0f));
	
	}
	void  update(float dt) override {
		if (Input::isKeyDown(GLFW_KEY_UP)) {
			camera.translate(glm::vec2(0.0f, 1.0f) * dt * 5.0f);
		}
		if (Input::isKeyDown(GLFW_KEY_DOWN)) {
			camera.translate(glm::vec2(0.0f, -1.0f) * dt * 5.0f);
		}
		if (Input::isKeyDown(GLFW_KEY_LEFT)) {
			camera.translate(glm::vec2(-1.0f, 0.0f) * dt * 5.0f);
		}
		if (Input::isKeyDown(GLFW_KEY_RIGHT)) {
			camera.translate(glm::vec2(1.0f, 0.0f) * dt * 5.0f);
		}

		for (auto& object : objects) {
			object->update(dt);
		}
	}

	

};
