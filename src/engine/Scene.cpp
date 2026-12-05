#include "engine/Scene.hpp"
#include "engine/AssetManager.hpp"

Scene::Scene() {
    auto debugShader = AssetManager::GetInstance().getShader("debug");
    if (!debugShader) {
        AssetManager::GetInstance().addShader("debug", RESOURCES_PATH "shaders/debug.glsl");
        debugShader = AssetManager::GetInstance().getShader("debug");
    }
    debugMat = std::make_shared<Material>(debugShader, nullptr);
}

void Scene::init() {
}

void Scene::addObject(std::shared_ptr<GameObject> object) {
    object->init();
    objects.push_back(object);
}

const std::vector<std::shared_ptr<GameObject>>& Scene::getGameObjects() const {
    return objects;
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

    for (auto& object : objects) {
        object->render(renderer);
    }

    renderer->render();
}
