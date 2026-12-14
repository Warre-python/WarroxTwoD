#pragma once
#include <string>
#include <vector>
#include <glm/vec4.hpp>
#include <stb_truetype/stb_truetype.h>
#include "engine/GameObject.hpp"

class Text : public GameObject {
public:
	Text(Scene* scene = nullptr,
		const std::string& initialText = "",
		const std::string& fontPath = RESOURCES_PATH "assets/fonts/PixelOperator8.ttf",
		float pixelHeight = 32.0f);
	~Text() = default;

	void init() override;
	void render(Renderer* renderer) override;

	void setText(const std::string& newText);
	const std::string& getText() const;

	void setColor(const glm::vec4& newColor);
	const glm::vec4& getColor() const;

	void setFont(const std::string& newFontPath, float newPixelHeight = 32.0f);

private:
	bool loadFont();
	void rebuildMesh();

	std::string text;
	std::string fontPath;
	float pixelHeight = 32.0f;
	glm::vec4 color{ 1.0f, 1.0f, 1.0f, 1.0f };

	static constexpr int initialAtlasDimension = 512;
	static constexpr int maxAtlasDimension = 4096;
	static constexpr int firstChar = 32;
	static constexpr int charCount = 95;

	int atlasWidth = initialAtlasDimension;
	int atlasHeight = initialAtlasDimension;
	std::vector<stbtt_bakedchar> bakedChars;
	std::shared_ptr<Texture> fontTexture;
	bool initialized = false;
	bool fontLoaded = false;
};
