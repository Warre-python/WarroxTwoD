#include "engine/Scene.hpp"

Scene::Scene() {

}

void Scene::init() {
    
}

void Scene::addObject(std::shared_ptr<GameObject> object) {
    object->init();
    objects.push_back(object);
}

void Scene::update(float dt) {
    for (auto& object : objects) {
        object->update(dt);
    }
}

void Scene::render(Renderer* renderer) {
    float width = static_cast<float>(renderer->getWindow().get_width());
    float height = static_cast<float>(renderer->getWindow().get_height());
    if (width <= 0.0f || height <= 0.0f) return;

    glm::mat4 view = camera.getView();
    glm::mat4 projection = camera.getProjection(width, height);

    renderer->beginScene(view, projection);

    // 2. Submit all objects to the renderer queue
    for (auto& object : objects) {
        object->render(renderer);
    }

    // 3. Draw everything in the queue
    renderer->render();
}