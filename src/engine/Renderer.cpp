#include "engine/Renderer.hpp"
#include "engine/Window.hpp"
#include <glad/glad.h>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

Renderer::Renderer(const Window& window) : window(window) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST); 
}

Renderer::~Renderer() {
}

void Renderer::clear() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::beginScene(const glm::mat4& view, const glm::mat4& projection) {
    m_ViewMatrix = view;
    m_ProjectionMatrix = projection;
}


void Renderer::submit(std::shared_ptr<Mesh> mesh, std::shared_ptr<Material> material, const glm::mat4& transform, const glm::vec4& color) {
    if (!mesh || !material) return;

    RenderCommand cmd;
    cmd.mesh = mesh;
    cmd.material = material;
    cmd.transform = transform;
    cmd.color = color;

    renderQueue.push_back(cmd);
}

void Renderer::render() {
    for (const auto& command : renderQueue) {
        if (!command.mesh || !command.material || !command.material->shader) continue;

        command.material->bind();

        // Pass the actual camera matrices to the shader instead of hardcoded identity matrices
        command.material->shader->setMat4("model", command.transform);
        command.material->shader->setMat4("view", m_ViewMatrix);
        command.material->shader->setMat4("projection", m_ProjectionMatrix);

        // Set the color uniform for this render command
        command.material->shader->setVec4("aColor", command.color);

        command.mesh->bind();
        glDrawElements(GL_TRIANGLES, command.mesh->getIndexCount(), GL_UNSIGNED_INT, 0);
        command.mesh->unbind();
    }

    renderQueue.clear();
}

void Renderer::renderOverlay(std::shared_ptr<Mesh> mesh, std::shared_ptr<Material> material, const glm::vec4& color) {
    if (!mesh || !material || !material->shader) return;

    GLboolean depthEnabled = glIsEnabled(GL_DEPTH_TEST);
    if (depthEnabled) glDisable(GL_DEPTH_TEST);

    material->bind();
    glm::mat4 identity(1.0f);
    material->shader->setMat4("model", identity);
    material->shader->setMat4("view", identity);
    material->shader->setMat4("projection", identity);
    material->shader->setVec4("aColor", color);

    mesh->bind();
    glDrawElements(GL_TRIANGLES, mesh->getIndexCount(), GL_UNSIGNED_INT, 0);
    mesh->unbind();

    if (depthEnabled) glEnable(GL_DEPTH_TEST);
}

void Renderer::present() {
    glfwSwapBuffers(glfwGetCurrentContext());
}