#include "engine/GameObject.hpp"
#include "engine/Scene.hpp"
#include "engine/Renderer.hpp"

GameObject::GameObject(std::shared_ptr<Mesh> mes, std::shared_ptr<Material> mat, std::shared_ptr<Scene> parentScene)
    : mesh(mes), material(mat), parentScene(parentScene) {
}

void GameObject::init() {

}


void GameObject::update(float dt) {
	
}

void GameObject::render(Renderer* renderer) {
    // 1. Render main sprite/mesh WITH full transform (position, rotation, scale)
    if (mesh && material) {
        renderer->submit(mesh, material, transform.getModelMatrix());
    }

    // 2. Render AABB debug mesh WITHOUT rotation (position + scale only)
    if (debugMaterial) {
        if (!debugMesh) {
            debugMesh = collider.getMesh();
        }

        glm::mat4 aabbModel = glm::mat4(1.0f);
        aabbModel = glm::translate(aabbModel, glm::vec3(transform.position.x, transform.position.y, 0.0f));
        aabbModel = glm::scale(aabbModel, glm::vec3(transform.scale.x, transform.scale.y, 1.0f));

        renderer->submit(debugMesh, debugMaterial, aabbModel);
    }
}
