#include "engine/Scene.hpp"

Scene::Scene() {}

void Scene::addObject(std::shared_ptr<GameObject> object) {
    objects.push_back(object);
}

void Scene::update(float dt) {
    for (auto& object : objects) {
        object->update(dt);
    }
}

void Scene::render(Renderer* renderer) {
    // 1. Send camera matrices to the renderer at the start of the scene render
    // (Assuming an 800x600 window aspect ratio for now)
    glm::mat4 view = camera.getView();
    glm::mat4 projection = camera.getProjection(800.0f, 600.0f);

    renderer->beginScene(view, projection);

    // 2. Submit all objects to the renderer queue
    for (auto& object : objects) {
        object->render(renderer);
    }

    // 3. Draw everything in the queue
    renderer->render();
}