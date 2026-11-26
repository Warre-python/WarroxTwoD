#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
	Camera();
	~Camera();

	glm::vec2 position{ 0.0f, 0.0f };
	float zoom = 1.0f;
	float rotation = 0.0f;

	glm::mat4 getProjection(float width, float height);
	glm::mat4 getView();
};