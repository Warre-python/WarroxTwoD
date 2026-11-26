#pragma once

#include <glm/vec2.hpp>
#include <array>

struct GLFWwindow;

class Input {
public:
    static void initialize(GLFWwindow* windowPointer);
    static void update();

    // Toetsenbord
    static bool isKeyPressed(int key);          // Enkel het frame waarin de toets wordt ingedrukt
    static bool isKeyDown(int key);             // Zolang de toets ingedrukt blijft
    static bool isKeyReleased(int key);         // Enkel het frame waarin de toets wordt losgelaten

    // Muis knoppen
    static bool isMouseButtonPressed(int button);   // Enkel het frame waarin de knop wordt ingedrukt
    static bool isMouseButtonDown(int button);      // Zolang de muisknop ingedrukt blijft
    static bool isMouseButtonReleased(int button);  // Enkel het frame waarin de knop wordt losgelaten

    // Muis beweging & scrollen
    static glm::vec2 getMousePosition();
    static glm::vec2 getMouseScrollOffset();    // Geeft de scroll-offset van DIT frame (X en Y)

private:
    // GLFW Scroll Callback (moet static zijn voor GLFW)
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);

    inline static GLFWwindow* window = nullptr;

    // Key & Muis arrays
    inline static std::array<bool, 350> currentKeys{ false };
    inline static std::array<bool, 350> previousKeys{ false };
    inline static std::array<bool, 8> currentMouseButtons{ false };
    inline static std::array<bool, 8> previousMouseButtons{ false };

    // Muis posities & scroll data
    inline static glm::vec2 currentMousePos{ 0.0f, 0.0f };
    inline static glm::vec2 scrollOffset{ 0.0f, 0.0f };
    inline static glm::vec2 scrollOffsetBuffer{ 0.0f, 0.0f }; // Vangt de tussentijdse callback op
};
