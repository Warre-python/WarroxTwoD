#pragma once

#include "engine/Scene.hpp"

class SettingsScene : public Scene {
public:
	SettingsScene() = default;
	~SettingsScene() = default;

	void init() override;
};
