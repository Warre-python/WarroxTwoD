#pragma once

#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <glm/glm.hpp>

#include "engine/Shader.hpp"
#include "engine/Texture.hpp"


class AssetManager {
public:
	static AssetManager& GetInstance() {
		static AssetManager instance;
		return instance;
	}

	AssetManager(const AssetManager&) = delete;
	AssetManager& operator=(const AssetManager&) = delete;

	void addShader(const std::string& name, const std::string& shaderPath);
	std::shared_ptr<Shader> getShader(const std::string& name);

	void addTexture(const std::string& name, const std::string& texturePath);
	std::shared_ptr<Texture> getTexture(const std::string& name);

	void generateTextureAtlas(const std::string& atlasName, const std::vector<std::string>& texturePaths, int tileWidth, int tileHeight, int columns);

	void clear() {
		shaders.clear();
		textures.clear();
	}

private:
	AssetManager();
	~AssetManager();

	std::unordered_map<std::string, std::shared_ptr<Shader>> shaders;
	std::unordered_map <std::string, std::shared_ptr<Texture>> textures;
};
