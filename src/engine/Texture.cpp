#include "engine/Texture.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image/stb_image.h>
#include "glad/glad.h"
#include "string"
#include "iostream"

Texture::Texture(const std::string& filepath) : name(filepath), textureID(0), width(0), height(0), channels(0) {
	// Load the texture from file using stb_image or similar library
	stbi_set_flip_vertically_on_load(true); // Flip the image vertically if needed
	unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &channels, 0);
	if (data) {
		// Ensure OpenGL function pointers have been loaded (glad)
		if (!glGenTextures) {
			std::cerr << "ERROR: OpenGL not initialized before creating Texture. "
				<< "Create an OpenGL context and load glad before constructing textures." << std::endl;
			stbi_image_free(data);
			return;
		}
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);
		// Set texture parameters
		// Use CLAMP_TO_EDGE for atlases to prevent wrapping artifacts
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		// Use NEAREST filtering to preserve pixel-art / blocky textures.
		// For mipmapped textures, use nearest mipmap sampling to avoid blur between levels.
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		// Determine the format based on the number of channels
		GLenum format = (channels == 4) ? GL_RGBA : (channels == 3) ? GL_RGB : (channels == 1) ? GL_RED : 0;
		if (format == 0) {
			std::cerr << "ERROR: Unsupported number of channels in texture: " << channels << std::endl;
			stbi_image_free(data);
			return;
		}
		// Upload the texture data to GPU
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		stbi_image_free(data);
	}
	else {
		std::cerr << "ERROR: Failed to load texture: " << filepath << std::endl;
	}
}

Texture::~Texture() {
	if (textureID != 0) {
		if (glDeleteTextures) {
			glDeleteTextures(1, &textureID);
		}
		else {
			// If GL isn't available, just warn; resource may not be freed on GPU side
			std::cerr << "WARNING: OpenGL not available when destroying Texture. GPU resource may not have been freed." << std::endl;
		}
	}
}

void Texture::bind() const {
	if (glBindTexture) glBindTexture(GL_TEXTURE_2D, textureID);
}

void Texture::unbind() const {
	if (glBindTexture) glBindTexture(GL_TEXTURE_2D, 0);
}
