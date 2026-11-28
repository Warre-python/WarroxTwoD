#pragma once
#include <vector>
#include <memory>
#include "engine/GameObject.hpp"
#include "engine/Camera.hpp"
#include "engine/Renderer.hpp"

class Scene {
public:
    Scene();
    virtual ~Scene() = default;

    Camera camera = Camera();

    void addObject(std::shared_ptr<GameObject> object);

    virtual void init();

    virtual void update(float dt);
    virtual void render(Renderer* renderer);

private:
    std::vector<std::shared_ptr<GameObject>> objects;
};