#pragma once

#include <vector>
#include <cstdint>
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Mesh {
public:
    Mesh() = default;
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    // Clean up GPU memory when the Mesh is destroyed
    ~Mesh() {
        if (glfwGetCurrentContext() != nullptr) {
            if (vao != 0) glDeleteVertexArrays(1, &vao);
            if (vbo != 0) glDeleteBuffers(1, &vbo);
            if (ebo != 0) glDeleteBuffers(1, &ebo);
        }
    }

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    void clear() {
        vertices.clear();
        indices.clear();
    }

    unsigned int vao = 0, vbo = 0, ebo = 0;

    int getIndexCount() const {
        return static_cast<int>(indices.size());
    }

    int getVertexCount() const {
        return static_cast<int>(vertices.size());
    }

    void setupMesh(const std::vector<float>& verts, const std::vector<unsigned int>& ind) {
        vertices = verts;
        indices = ind;
        if (vao == 0) {
            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &vbo);
            glGenBuffers(1, &ebo);
        }
        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        // Each vertex has 4 floats total: 2 for position (x, y) + 2 for texCoords (u, v)
        GLsizei stride = 4 * sizeof(float);

        // Vertex positions: 2 floats (x, y), offset = 0
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (void*)0);
        glEnableVertexAttribArray(0);

        // Texture coordinates: 2 floats (u, v), offset = 2 floats (skip x and y)
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, stride, (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
    }

    void setupMeshNoTexture(const std::vector<float>& verts, const std::vector<unsigned int>& ind) {
        vertices = verts;
        indices = ind;
        if (vao == 0) {
            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &vbo);
            glGenBuffers(1, &ebo);
        }
        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        // Each vertex has 4 floats total: 2 for position (x, y) + 2 for texCoords (u, v)
        GLsizei stride = 4 * sizeof(float);

        // Vertex positions: 2 floats (x, y), offset = 0
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, (void*)0);
        glEnableVertexAttribArray(0);

     

        glBindVertexArray(0);
    }

    // Bind the VAO so OpenGL knows which mesh to draw
    void bind() const {
        glBindVertexArray(vao);
    }

    // Unbind the VAO
    void unbind() const {
        glBindVertexArray(0);
    }
};