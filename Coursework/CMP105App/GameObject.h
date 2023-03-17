#pragma once

#include <SFML/Graphics.hpp>

class GameObject : public sf::Transformable {
public:
	virtual void handleInput(float delta);
	virtual void update(float delta);
};