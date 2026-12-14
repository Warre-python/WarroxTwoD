#include "engine/Text.hpp"
#include "engine/AssetManager.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>

Text::Text(Scene* scene, const std::string& initialText, const std::string& fontPath, float pixelHeight)
	: GameObject(nullptr, nullptr, scene), text(initialText), fontPath(fontPath), pixelHeight(pixelHeight) {
}

void Text::init() {
	auto shader = AssetManager::GetInstance().getShader("text");
	if (!shader) {
		AssetManager::GetInstance().addShader("text", RESOURCES_PATH "shaders/text.glsl");
		shader = AssetManager::GetInstance().getShader("text");
	}

	loadFont();
	material = std::make_shared<Material>(shader, fontTexture);
	initialized = true;
	rebuildMesh();
}

void Text::render(Renderer* renderer) {
	if (!mesh || !material || text.empty()) return;
	renderer->submit(mesh, material, transform.getModelMatrix(), color);
}

void Text::setText(const std::string& newText) {
	if (text == newText) return;
	text = newText;
	if (initialized) {
		rebuildMesh();
	}
}

const std::string& Text::getText() const {
	return text;
}

void Text::setColor(const glm::vec4& newColor) {
	color = newColor;
}

const glm::vec4& Text::getColor() const {
	return color;
}

void Text::setFont(const std::string& newFontPath, float newPixelHeight) {
	fontPath = newFontPath;
	pixelHeight = newPixelHeight;
	if (initialized) {
		loadFont();
		if (material) {
			material->textures.clear();
			material->textures.push_back(fontTexture);
		}
		rebuildMesh();
	}
}

bool Text::loadFont() {
	fontLoaded = false;
	std::ifstream file(fontPath, std::ios::binary | std::ios::ate);
	if (!file.is_open()) {
		std::cerr << "ERROR: Failed to open font file: " << fontPath << std::endl;
		return false;
	}

	std::streamsize size = file.tellg();
	if (size <= 0) {
		std::cerr << "ERROR: Empty font file: " << fontPath << std::endl;
		return false;
	}

	std::vector<unsigned char> ttfBuffer(static_cast<size_t>(size));
	file.seekg(0, std::ios::beg);
	if (!file.read(reinterpret_cast<char*>(ttfBuffer.data()), size)) {
		std::cerr << "ERROR: Failed to read font file: " << fontPath << std::endl;
		return false;
	}

	if (!std::isfinite(pixelHeight) || pixelHeight <= 0.0f) {
		std::cerr << "ERROR: Invalid font pixel height for: " << fontPath << std::endl;
		return false;
	}

	int bakeResult = 0;
	std::vector<unsigned char> alphaBitmap;
	bakedChars.resize(charCount);
	for (atlasWidth = initialAtlasDimension; atlasWidth <= maxAtlasDimension; atlasWidth *= 2) {
		atlasHeight = atlasWidth;
		alphaBitmap.assign(static_cast<size_t>(atlasWidth) * atlasHeight, 0);
		bakeResult = stbtt_BakeFontBitmap(
			ttfBuffer.data(), 0,
			pixelHeight,
			alphaBitmap.data(), atlasWidth, atlasHeight,
			firstChar, charCount,
			bakedChars.data()
		);
		if (bakeResult > 0) {
			break;
		}
	}

	if (bakeResult <= 0) {
		std::cerr << "ERROR: Failed to bake font bitmap within the maximum atlas size for: " << fontPath << std::endl;
		return false;
	}

	std::vector<unsigned char> rgbaBitmap(static_cast<size_t>(atlasWidth) * atlasHeight * 4, 255);
	for (int i = 0; i < atlasWidth * atlasHeight; ++i) {
		rgbaBitmap[i * 4 + 3] = alphaBitmap[i];
	}

	fontTexture = std::make_shared<Texture>(rgbaBitmap.data(), atlasWidth, atlasHeight, fontPath);
	fontLoaded = true;
	return true;
}

void Text::rebuildMesh() {
	if (!fontLoaded || text.empty()) {
		mesh.reset();
		collider = AABB{ 0.0f, 0.0f, 0.0f, 0.0f };
		return;
	}

	std::vector<float> vertices;
	std::vector<unsigned int> indices;
	vertices.reserve(text.size() * 16);
	indices.reserve(text.size() * 6);

	float cursorX = 0.0f;
	float cursorY = 0.0f;
	const float invScale = 1.0f / 32.0f;

	float minX = std::numeric_limits<float>::max();
	float maxX = std::numeric_limits<float>::lowest();
	float minY = std::numeric_limits<float>::max();
	float maxY = std::numeric_limits<float>::lowest();

	for (unsigned char ch : text) {
		if (ch == '\n') {
			cursorX = 0.0f;
			cursorY += pixelHeight;
			continue;
		}
		if (ch < firstChar || ch >= firstChar + charCount) {
			continue;
		}

		stbtt_aligned_quad q;
		stbtt_GetBakedQuad(bakedChars.data(), atlasWidth, atlasHeight, ch - firstChar, &cursorX, &cursorY, &q, 1);

		float x0 = q.x0 * invScale;
		float x1 = q.x1 * invScale;
		float y0 = -q.y1 * invScale;
		float y1 = -q.y0 * invScale;

		minX = std::min(minX, x0);
		maxX = std::max(maxX, x1);
		minY = std::min(minY, y0);
		maxY = std::max(maxY, y1);

		unsigned int base = static_cast<unsigned int>(vertices.size() / 4);
		vertices.insert(vertices.end(), {
			x0, y1, q.s0, q.t0,
			x0, y0, q.s0, q.t1,
			x1, y0, q.s1, q.t1,
			x1, y1, q.s1, q.t0
		});

		indices.insert(indices.end(), {
			base + 0, base + 1, base + 2,
			base + 0, base + 2, base + 3
		});
	}

	if (vertices.empty()) {
		mesh.reset();
		collider = AABB{ 0.0f, 0.0f, 0.0f, 0.0f };
		return;
	}

	if (!mesh) {
		mesh = std::make_shared<Mesh>();
	}
	mesh->setupMesh(vertices, indices);

	collider = AABB{
		(maxX - minX) * 0.5f,
		(maxY - minY) * 0.5f,
		(minX + maxX) * 0.5f,
		(minY + maxY) * 0.5f
	};
}
