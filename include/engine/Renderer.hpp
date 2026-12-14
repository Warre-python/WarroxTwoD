#pragma once

#include "engine/Window.hpp"
#include "engine/Shader.hpp"
#include "engine/Mesh.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <cstdint>
#include <memory>
#include <string>
#include "engine/Material.hpp"

struct RenderCommand {
    std::shared_ptr<Mesh> mesh;
    std::shared_ptr<Material> material;
    glm::mat4 transform;
    glm::vec4 color = glm::vec4(1.0f);  // Color uniform
};

class Renderer {
public:
    Renderer(const Window& window);
    ~Renderer();
    void clear();

    void beginScene(const glm::mat4& view, const glm::mat4& projection);

    void submit(std::shared_ptr<Mesh> mesh, std::shared_ptr<Material> material, const glm::mat4& transform, const glm::vec4& color = glm::vec4(1.0f));
    
    void render();
    void renderOverlay(std::shared_ptr<Mesh> mesh, std::shared_ptr<Material> material, const glm::vec4& color);
    void present();

    const Window& getWindow() const { return window; }

private:
    const Window& window;
    std::vector<RenderCommand> renderQueue;
    glm::mat4 m_ViewMatrix = glm::mat4(1.0f);
    glm::mat4 m_ProjectionMatrix = glm::mat4(1.0f);
};