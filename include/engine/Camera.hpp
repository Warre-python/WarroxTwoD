#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
	Camera();
	~Camera();

	glm::vec2 position{ 0.0f, 0.0f };
	float zoom = 100.0f;
	float rotation = 0.0f;

	glm::mat4 getProjection(float width, float height);
	glm::mat4 getView();

    // --- Position ---
    void setPosition(const glm::vec2& newPosition) {
        position = newPosition;
    }

    void translate(const glm::vec2& offset) {
        position += offset;
    }

    // --- Rotation (accepts degrees, stores radians) ---
    void setRotation(float degrees) {
        rotation = glm::radians(degrees);
    }

    void rotate(float degrees) {
        rotation += glm::radians(degrees);
    }

    // --- Zoom ---
    void setZoom(float newZoom) {
        zoom = newZoom;
    }

    void zoomBy(float factor) {
        zoom *= factor;
    }


};