#pragma once
#include <memory>
#include "engine/Mesh.hpp"
#include "engine/Material.hpp"
#include "engine/Transform.hpp"

#include "engine/Renderer.hpp"

class GameObject {
public:
    // Accept shared pointers instead of raw pointers
    GameObject(std::shared_ptr<Mesh> mes, std::shared_ptr<Material> mat);
    virtual ~GameObject() = default; // Use default destructor if smart pointers handle cleanup

    Transform transform;
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Material> material;

    virtual void update(float dt);
    virtual void render(Renderer* renderer);
};