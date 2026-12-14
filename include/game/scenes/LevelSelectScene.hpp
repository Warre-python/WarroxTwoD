#pragma once

#include "engine/Scene.hpp"

class LevelSelectScene : public Scene {
public:
	LevelSelectScene() = default;
	~LevelSelectScene() = default;

	void init() override;
};
