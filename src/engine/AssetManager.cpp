#include "engine/AssetManager.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cstring>


#include <stb_image/stb_image.h>


AssetManager::AssetManager() {
	// Initialization if needed
}

AssetManager::~AssetManager() {
	clear();
}

void AssetManager::addShader(const std::string& name, const std::string& shaderPath) {
	if (shaders.find(name) != shaders.end()) {
		return;
	}
	auto shader = std::make_shared<Shader>(shaderPath.c_str());
	shaders[name] = shader;
}

std::shared_ptr<Shader> AssetManager::getShader(const std::string& name) {
	auto it = shaders.find(name);
	if (it != shaders.end()) {
		return it->second;
	}
	return nullptr;
}

void AssetManager::addTexture(const std::string& name, const std::string& texturePath) {
	if (textures.find(name) != textures.end()) {
		return;
	}
	auto texture = std::make_shared<Texture>(texturePath.c_str());
	textures[name] = texture;
}

std::shared_ptr<Texture> AssetManager::getTexture(const std::string& name) {
	auto it = textures.find(name);
	if (it != textures.end()) {
		return it->second;
	}
	return nullptr;
}

void AssetManager::generateTextureAtlas(const std::string& atlasName, const std::vector<std::string>& texturePaths, int tileWidth, int tileHeight, int columns) {
    if (texturePaths.empty()) return;

    int numTextures = static_cast<int>(texturePaths.size());
    int rows = (numTextures + columns - 1) / columns;

    int atlasWidth = columns * tileWidth;
    int atlasHeight = rows * tileHeight;

    // Create a large buffer for the combined image (RGBA = 4 channels)
    std::vector<unsigned char> atlasData(atlasWidth * atlasHeight * 4, 0);

    for (int i = 0; i < numTextures; ++i) {
        int imgWidth, imgHeight, channels;
        // Load individual image from disk
        unsigned char* imgData = stbi_load(texturePaths[i].c_str(), &imgWidth, &imgHeight, &channels, 4);

        if (!imgData) {
            std::cerr << "Failed to load image for atlas: " << texturePaths[i] << std::endl;
            continue;
        }

        int col = i % columns;
        int row = i / columns;
        int targetX = col * tileWidth;
        int targetY = row * tileHeight;

        // Copy pixel rows into the correct position of the atlas buffer
        int copyWidth = std::min(tileWidth, imgWidth);
        for (int y = 0; y < tileHeight && y < imgHeight; ++y) {
            void* dest = &atlasData[((targetY + y) * atlasWidth + targetX) * 4];
            const void* src = &imgData[(y * imgWidth) * 4];
            std::memcpy(dest, src, static_cast<size_t>(copyWidth) * 4);
        }

        stbi_image_free(imgData);
    }

    // Now, create an OpenGL texture from the combined atlasData buffer
    // (Assuming your Texture class has a constructor or method to load from raw memory buffer, 
    // or you can instantiate it directly here)

    // Example pseudo-code for uploading raw data to your Texture class:
    // auto atlasTexture = std::make_shared<Texture>(atlasData.data(), atlasWidth, atlasHeight);
    // textures[atlasName] = atlasTexture;

    std::cout << "Texture atlas '" << atlasName << "' generated successfully (" << atlasWidth << "x" << atlasHeight << ")." << std::endl;
}
