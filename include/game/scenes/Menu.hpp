#pragma once

#include "engine/Scene.hpp"

class Menu : public Scene {
public:
	Menu() = default;
	~Menu() = default;

	void init() override;
	void update(float dt) override;
};
