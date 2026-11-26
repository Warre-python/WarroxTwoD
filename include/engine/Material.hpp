#pragma once

#include "engine/Texture.hpp"
#include "engine/Shader.hpp"
#include <memory>
#include <vector>
#include <glm/glm.hpp>

class Material {
public:
    std::shared_ptr<Shader> shader;
    std::vector<std::shared_ptr<Texture>> textures;
    glm::vec3 diffuseColor = glm::vec3(1.0f);

    Material(std::shared_ptr<Shader> s, std::shared_ptr<Texture> diffuseTexture)
        : shader(s) {
        textures.push_back(diffuseTexture);
    }

    void bind() {
        if (!shader) return;

        // 1. Activate the shader program
        shader->bind();


        // 3. Bind all associated textures to their texturing units
        for (size_t i = 0; i < textures.size(); ++i) {
            if (textures[i]) {
                textures[i]->bind(); // e.g., glActiveTexture(GL_TEXTURE0 + i); glBindTexture(...)
                
            }
        }
    }
};