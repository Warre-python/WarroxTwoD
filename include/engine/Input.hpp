#pragma once

#include <glm/vec2.hpp>
#include <array>
#include <string>

struct GLFWwindow;
class Camera;
struct AABB;
class Transform;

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
	static glm::vec2 getMouseWorldPosition(const Camera& camera);
	static glm::vec2 getMouseScrollOffset();    // Geeft de scroll-offset van DIT frame (X en Y)

	static bool isMouseOver(const glm::vec2& position, const glm::vec2& size, const Camera& camera); // Check of de muis over een rechthoekig gebied is in world space
	static bool isMouseOver(const AABB& aabb, const Transform& transform, const Camera& camera); // Check of de muis over een AABB collider is in world space
	static const std::string& getTypedText();

private:
    // GLFW Scroll Callback (moet static zijn voor GLFW)
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void charCallback(GLFWwindow* window, unsigned int codepoint);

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
    inline static std::string typedText;
    inline static std::string typedTextBuffer;
};
