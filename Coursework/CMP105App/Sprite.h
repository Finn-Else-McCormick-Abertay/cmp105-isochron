#pragma once

#include <string>
#include "GameObject.h"

class Sprite : public GameObject, public sf::Sprite {
public:
	void render(sf::RenderWindow* window);

	void setTexture(std::string textureIdentifier);
};