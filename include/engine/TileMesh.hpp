#pragma once
#include <memory>
#include <vector>
#include <iostream>
#include "engine/Mesh.hpp"


inline std::shared_ptr<Mesh> createTileMesh(int tileIndex, int numColumns, int numRows) {

    int adjustedIndex = tileIndex - 1;
    int col = adjustedIndex % numColumns;
    int row = adjustedIndex / numColumns;

    float uSize = 1.0f / static_cast<float>(numColumns);
    float vSize = 1.0f / static_cast<float>(numRows);

    float uMin = col * uSize;
    float uMax = (col + 1) * uSize;

    // Invert V coordinates for OpenGL bottom-up coordinate system
    float vMin = 1.0f - ((row + 1) * vSize);
    float vMax = 1.0f - (row * vSize);

    std::vector<float> vertices = {
        // positions      // uv coordinates
        -0.5f,  0.5f,     uMin, vMax, // Top-Left
        -0.5f, -0.5f,     uMin, vMin, // Bottom-Left
         0.5f, -0.5f,     uMax, vMin, // Bottom-Right
         0.5f,  0.5f,     uMax, vMax  // Top-Right
    };

    std::vector<unsigned int> indices = {
        0, 1, 2,
        0, 2, 3
    };

    auto mesh = std::make_shared<Mesh>();
    mesh->setupMesh(vertices, indices);

    return mesh;
}

inline void updateTileMeshUVs(Mesh& mesh, int tileIndex, int numColumns, int numRows, bool flipped) {
    int adjustedIndex = tileIndex - 1;
    int col = adjustedIndex % numColumns;
    int row = adjustedIndex / numColumns;

    float uSize = 1.0f / static_cast<float>(numColumns);
    float vSize = 1.0f / static_cast<float>(numRows);

    float uMin = col * uSize;
    float uMax = (col + 1) * uSize;
    float vMin = 1.0f - ((row + 1) * vSize);
    float vMax = 1.0f - (row * vSize);

    if (flipped) {
        float temp = uMin;
        uMin = uMax;
        uMax = temp;
    }

    // Update the UV floats in the CPU-side vertex buffer (layout: x,y,u,v per vertex)
    mesh.vertices[2]  = uMin; mesh.vertices[3]  = vMax; // Top-Left
    mesh.vertices[6]  = uMin; mesh.vertices[7]  = vMin; // Bottom-Left
    mesh.vertices[10] = uMax; mesh.vertices[11] = vMin; // Bottom-Right
    mesh.vertices[14] = uMax; mesh.vertices[15] = vMax; // Top-Right

    // Push only the vertex data to the GPU without reallocating
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0,
        static_cast<GLsizeiptr>(mesh.vertices.size() * sizeof(float)),
        mesh.vertices.data());
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}