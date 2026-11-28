#pragma once
#include <memory>
#include <vector>
#include <iostream>
#include "engine/Mesh.hpp"

inline std::shared_ptr<Mesh> createTileMesh(int tileIndex, int imageWidth, int imageHeight, int tileSize = 16) {
    int numColumns = imageWidth / tileSize;
    int numRows = imageHeight / tileSize;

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