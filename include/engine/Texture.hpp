#pragma once
#include "string"

class Texture {
public:
	Texture(const std::string& filepath);
	Texture(const unsigned char* rgbaData, int width, int height, const std::string& name = "memory_texture");
	Texture(const Texture&) = delete;
	Texture& operator=(const Texture&) = delete;
	~Texture();
	unsigned int textureID;
	std::string name;
	void bind() const;
	void unbind() const;
	int width, height;
private:
	int channels;
};