#pragma once
#include <memory>
#include <cmath>
#include "engine/Mesh.hpp"
#include "engine/Material.hpp"
#include "engine/Transform.hpp"
#include "engine/Renderer.hpp"
#include "engine/Scene.hpp"

class Scene;

struct AABB {
    float halfWidth = 0.5f;
    float halfHeight = 0.5f;
    float offsetX = 0.0f;
    float offsetY = 0.0f;

    std::shared_ptr<Mesh> getMesh() const {
        float minX = offsetX - halfWidth;
        float maxX = offsetX + halfWidth;
        float minY = offsetY - halfHeight;
        float maxY = offsetY + halfHeight;

        // 4 floats per vertex (matches stride = 4 * sizeof(float) in Mesh.hpp)
        std::vector<float> vertices = {
            minX, minY,  0.0f, 0.0f, // Bottom-left
            maxX, minY,  1.0f, 0.0f, // Bottom-right
            maxX, maxY,  1.0f, 1.0f, // Top-right
            minX, maxY,  0.0f, 1.0f  // Top-left
        };

        std::vector<unsigned int> indices = {
            0, 1, 2,
            2, 3, 0
        };

        auto mesh = std::make_shared<Mesh>();
        mesh->setupMeshNoTexture(vertices, indices);
        return mesh;
    }


    static bool checkCollision(const AABB& a, float ax, float ay,
        const AABB& b, float bx, float by) {
        float centerAx = ax + a.offsetX;
        float centerAy = ay + a.offsetY;
        float centerBx = bx + b.offsetX;
        float centerBy = by + b.offsetY;

        return std::abs(centerAx - centerBx) < (a.halfWidth + b.halfWidth) &&
            std::abs(centerAy - centerBy) < (a.halfHeight + b.halfHeight);
    }
};


class GameObject {
public:
    GameObject(std::shared_ptr<Mesh> mes, std::shared_ptr<Material> mat, std::shared_ptr<Scene> parentScene = nullptr);
    virtual ~GameObject() = default;

    Transform transform;
    AABB collider; // Attach the AABB directly to GameObject
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Material> material;
    std::shared_ptr<Mesh> debugMesh;
    std::shared_ptr<Material> debugMaterial; 

    bool isCollidingWith(const GameObject& other) const {
        AABB scaledA = {
            collider.halfWidth * transform.scale.x,
            collider.halfHeight * transform.scale.y,
            collider.offsetX * transform.scale.x,
            collider.offsetY * transform.scale.y
        };

        AABB scaledB = {
            other.collider.halfWidth * other.transform.scale.x,
            other.collider.halfHeight * other.transform.scale.y,
            other.collider.offsetX * other.transform.scale.x,
            other.collider.offsetY * other.transform.scale.y
        };

        return AABB::checkCollision(
            scaledA, transform.position.x, transform.position.y,
            scaledB, other.transform.position.x, other.transform.position.y
        );
    }


    virtual void init();
    virtual void update(float dt);
    virtual void render(Renderer* renderer);

protected:
    std::shared_ptr<Scene> parentScene;
};
