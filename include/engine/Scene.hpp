#pragma once
#include <vector>
#include <memory>
#include "engine/GameObject.hpp"
#include "engine/Camera.hpp"
#include "engine/Renderer.hpp"

class GameObject;

class Scene {
public:
    Scene();
    virtual ~Scene() = default;

    Camera camera = Camera();

    void addObject(std::shared_ptr<GameObject> object);
    const std::vector<std::shared_ptr<GameObject>>& getGameObjects() const;

    virtual void init();

    virtual void update(float dt);
    virtual void render(Renderer* renderer);


protected:
    std::shared_ptr<Material> debugMat; 
    std::vector<std::shared_ptr<GameObject>> objects;
};
