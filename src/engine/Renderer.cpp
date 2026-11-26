#include "engine/Renderer.hpp"
#include "engine/Window.hpp"
#include <glad/glad.h>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

Renderer::Renderer(const Window& window) : window(window) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST); // Don't forget depth testing for 3D/layers!
}

Renderer::~Renderer() {
}

void Renderer::clear() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// Single, clean submit function using smart pointers and Material
void Renderer::submit(std::shared_ptr<Mesh> mesh, std::shared_ptr<Material> material, const glm::mat4& transform) {
    if (!mesh || !material) return;

    RenderCommand cmd;
    cmd.mesh = mesh;
    cmd.material = material;
    cmd.transform = transform;

    renderQueue.push_back(cmd);
}

void Renderer::render() {
    // 1. Loop through all submitted commands and draw them
    for (const auto& command : renderQueue) {
        if (!command.mesh || !command.material || !command.material->shader) continue;

        // Bind the material (activates shader, binds textures, sets material uniforms)
        command.material->bind();

        // Pass transformation matrices to the shader
        command.material->shader->setMat4("model", command.transform);
        command.material->shader->setMat4("view", glm::mat4(1.0f));       // Replace with your camera view matrix later
        command.material->shader->setMat4("projection", glm::mat4(1.0f)); // Replace with your projection matrix later

        // Bind mesh and draw
        command.mesh->bind();
        glDrawElements(GL_TRIANGLES, command.mesh->getIndexCount(), GL_UNSIGNED_INT, 0);
        command.mesh->unbind();
    }

    // 2. Clear the queue for the next frame
    renderQueue.clear();

    // 3. Swap buffers
    glfwSwapBuffers(glfwGetCurrentContext());
}