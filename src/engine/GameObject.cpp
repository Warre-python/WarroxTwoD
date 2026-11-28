#include "engine/GameObject.hpp"

#include "engine/Renderer.hpp"

GameObject::GameObject(std::shared_ptr<Mesh> mes, std::shared_ptr<Material> mat) : mesh(mes), material(mat) {
	
}

void GameObject::init() {

}


void GameObject::update(float dt) {
	
}

void GameObject::render(Renderer* renderer) {
    if (mesh && material) {
        renderer->submit(mesh, material, transform.getModelMatrix());
    }
}