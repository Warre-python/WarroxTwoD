#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Transform {
public:
    glm::vec2 position = glm::vec2(0.0f);
    float rotation = 0.0f;            // Stored in radians (Z-axis)
    glm::vec2 scale = glm::vec2(1.0f);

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

    // --- Scale ---
    void setScale(const glm::vec2& newScale) {
        scale = newScale;
    }

    void setScale(float uniformScale) {
        scale = glm::vec2(uniformScale);
    }

    void scaleBy(const glm::vec2& factor) {
        scale *= factor;
    }

    // --- Matrix Generation ---
    glm::mat4 getModelMatrix() const {
        glm::mat4 model = glm::mat4(1.0f);

        // Pass vec3 for 3D transformations (z = 0.0f for 2D)
        model = glm::translate(model, glm::vec3(position, 0.0f));

        // Use rotation directly since it's already a float in radians
        model = glm::rotate(model, rotation, glm::vec3(0.0f, 0.0f, 1.0f));

        // Pass vec3 for scale (z = 1.0f for 2D depth scaling)
        model = glm::scale(model, glm::vec3(scale, 1.0f));

        return model;
    }
};