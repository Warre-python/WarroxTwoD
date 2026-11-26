#include "engine/Camera.hpp"

Camera::Camera() {

};

Camera::~Camera() {

};

glm::mat4 Camera::getProjection(float width, float height) {
	float halfW = (width * 0.5f) / zoom;
	float halfH = (height * 0.5f) / zoom;
	return glm::ortho(-halfW, halfW, -halfH, halfH, -1.0f, 1.0f);
};

glm::mat4 Camera::getView() {
	glm::mat4 view(1.0f);
	view = glm::rotate(view, -rotation, glm::vec3(0.0f, 0.0f, 1.0f));
	view = glm::translate(view, glm::vec3(-position, 0.0f));
	return view;
};