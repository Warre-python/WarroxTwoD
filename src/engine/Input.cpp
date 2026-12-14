#include "engine/Input.hpp"

#include <GLFW/glfw3.h>
#include "engine/Camera.hpp"
#include "engine/GameObject.hpp"
#include "engine/Transform.hpp"
#include "engine/Window.hpp"

void Input::initialize(GLFWwindow* windowPointer) {
    window = windowPointer;

    // Koppel de statische scroll-callback aan GLFW
    glfwSetScrollCallback(window, Input::scrollCallback);
    glfwSetCharCallback(window, Input::charCallback);
}

void Input::update() {
    if (!window) return;

    // 1. Synchroniseer frames voor toetsen en muisknoppen
    previousKeys = currentKeys;
    previousMouseButtons = currentMouseButtons;

    // 2. Verwerk de scrollbuffer naar het actieve frame en reset de buffer
    scrollOffset = scrollOffsetBuffer;
    scrollOffsetBuffer = glm::vec2(0.0f, 0.0f);
    typedText = typedTextBuffer;
    typedTextBuffer.clear();

    // 3. Polling toetsenbord
    for (int i = 0; i < GLFW_KEY_LAST; ++i) {
        currentKeys[i] = (glfwGetKey(window, i) == GLFW_PRESS);
    }

    // 4. Polling muisknoppen
    for (int i = 0; i < GLFW_MOUSE_BUTTON_LAST; ++i) {
        currentMouseButtons[i] = (glfwGetMouseButton(window, i) == GLFW_PRESS);
    }

    // 5. Muispositie updaten
    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    currentMousePos = glm::vec2(static_cast<float>(mouseX), static_cast<float>(mouseY));
}

// GLFW Callback: wordt door GLFW aangeroepen zodra het wiel beweegt
void Input::scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    scrollOffsetBuffer.x += static_cast<float>(xoffset);
    scrollOffsetBuffer.y += static_cast<float>(yoffset); // y is meestal het verticale scrollen
}

void Input::charCallback(GLFWwindow* window, unsigned int codepoint) {
    if (codepoint >= 32 && codepoint < 127) {
        typedTextBuffer.push_back(static_cast<char>(codepoint));
    }
}

const std::string& Input::getTypedText() {
    return typedText;
}

// --- TOETSENBORD LOGICA ---
bool Input::isKeyPressed(int key) {
    if (key < 0 || key >= GLFW_KEY_LAST) return false;
    return currentKeys[key] && !previousKeys[key];
}

bool Input::isKeyDown(int key) {
    if (key < 0 || key >= GLFW_KEY_LAST) return false;
    return currentKeys[key];
}

bool Input::isKeyReleased(int key) {
    if (key < 0 || key >= GLFW_KEY_LAST) return false;
    return !currentKeys[key] && previousKeys[key];
}

// --- MUIS LOGICA ---
bool Input::isMouseButtonPressed(int button) {
    if (button < 0 || button >= GLFW_MOUSE_BUTTON_LAST) return false;
    return currentMouseButtons[button] && !previousMouseButtons[button];
}

bool Input::isMouseButtonDown(int button) {
    if (button < 0 || button >= GLFW_MOUSE_BUTTON_LAST) return false;
    return currentMouseButtons[button];
}

bool Input::isMouseButtonReleased(int button) {
    if (button < 0 || button >= GLFW_MOUSE_BUTTON_LAST) return false;
    return !currentMouseButtons[button] && previousMouseButtons[button];
}

glm::vec2 Input::getMousePosition() {
    return currentMousePos;
}

glm::vec2 Input::getMouseScrollOffset() {
	return scrollOffset;
}

glm::vec2 Input::getMouseWorldPosition(const Camera& camera) {
	glm::vec2 screenMousePos = Input::getMousePosition();

	float windowWidth = static_cast<float>(Window::get_width());
	float windowHeight = static_cast<float>(Window::get_height());
	if (windowWidth <= 0.0f || windowHeight <= 0.0f) {
		return camera.position;
	}

	// Calculate camera viewport bounds
	float halfW = (windowWidth * 0.5f) / camera.zoom;
	float halfH = (windowHeight * 0.5f) / camera.zoom;

	// Convert screen coordinates to world coordinates
	// X: screen (0 to width) -> world (camera.x - halfW to camera.x + halfW)
	float worldX = camera.position.x + halfW * 2.0f * (screenMousePos.x / windowWidth - 0.5f);
	// Y: screen (0 to height, inverted) -> world (camera.y - halfH to camera.y + halfH)
	// screenMousePos.y goes from 0 (top) to windowHeight (bottom), need to flip it
	float worldY = camera.position.y + halfH * 2.0f * (0.5f - screenMousePos.y / windowHeight);

	return glm::vec2(worldX, worldY);
}

bool Input::isMouseOver(const glm::vec2& position, const glm::vec2& size, const Camera& camera) {
	AABB box{ size.x * 0.5f, size.y * 0.5f, 0.0f, 0.0f };
	glm::vec2 worldMouse = getMouseWorldPosition(camera);
	return box.containsPoint(position.x, position.y, worldMouse.x, worldMouse.y);
}

bool Input::isMouseOver(const AABB& aabb, const Transform& transform, const Camera& camera) {
	glm::vec2 worldMouse = getMouseWorldPosition(camera);
	AABB scaled = aabb.scaled(transform.scale);
	return scaled.containsPoint(transform.position.x, transform.position.y, worldMouse.x, worldMouse.y);
}
