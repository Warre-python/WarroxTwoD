#include "engine/Input.hpp"

#include <GLFW/glfw3.h>

void Input::initialize(GLFWwindow* windowPointer) {
    window = windowPointer;

    // Koppel de statische scroll-callback aan GLFW
    glfwSetScrollCallback(window, Input::scrollCallback);
}

void Input::update() {
    if (!window) return;

    // 1. Synchroniseer frames voor toetsen en muisknoppen
    previousKeys = currentKeys;
    previousMouseButtons = currentMouseButtons;

    // 2. Verwerk de scrollbuffer naar het actieve frame en reset de buffer
    scrollOffset = scrollOffsetBuffer;
    scrollOffsetBuffer = glm::vec2(0.0f, 0.0f);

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
