#pragma once
#include <vector>
#include <memory>
#include "engine/GameObject.hpp"
#include "engine/Camera.hpp"
#include "engine/Renderer.hpp"

class GameObject;
class SceneManager;

class Scene {
public:
    Scene();
    virtual ~Scene() = default;

    Camera camera = Camera();

    void setSceneManager(SceneManager* manager) { sceneManager = manager; }
    SceneManager* getSceneManager() const { return sceneManager; }

    void addObject(std::shared_ptr<GameObject> object);
    const std::vector<std::shared_ptr<GameObject>>& getGameObjects() const;

    virtual void init();

    virtual void update(float dt);
    virtual void render(Renderer* renderer);


protected:
    SceneManager* sceneManager = nullptr;
    std::shared_ptr<Material> debugMat; 
    std::vector<std::shared_ptr<GameObject>> objects;
};
