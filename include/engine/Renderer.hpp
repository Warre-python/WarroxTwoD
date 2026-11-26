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
};

class Renderer {
public:
    Renderer(const Window& window);
    ~Renderer();
    void clear();

    void submit(std::shared_ptr<Mesh> mesh, std::shared_ptr<Material> material, const glm::mat4& transform);
    
    void render();

private:
    const Window& window;
    std::vector<RenderCommand> renderQueue;
};