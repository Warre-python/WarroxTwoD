#pragma once
#include "string"

class Texture {
public:
	Texture(const std::string& filepath);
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