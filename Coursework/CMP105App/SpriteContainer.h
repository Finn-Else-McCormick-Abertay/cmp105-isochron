#pragma once
#include "Global.h"
#include "GameObject.h"

#include <SFML/Graphics.hpp>
#include <string>
#include "Vector2.h"

class SpriteContainer : public GameObject, public IRenderedObject {
	sf::Sprite sprite;

	float tileWidth, tileHeight;
	int tileX, tileY;
	bool visible;

public:

	SpriteContainer(int renderLayer, std::string textureIdentifier, float tileWidth, float tileHeight, int tileX, int tileY);
	SpriteContainer(int renderLayer, std::string textureIdentifier, float tileWidth, float tileHeight);
	SpriteContainer(int renderLayer, std::string textureIdentifier);
	SpriteContainer();

	void setTexture(std::string textureIdentifier);
	void setTileDimensions(float tileWidth, float tileHeight);
	void setTileDimensions(const Vector2& dimensions);
	void setTilePosition(int tileX, int tileY);
	void setTilePosition(const Vector2& tilePos);

	void update(float delta);
	void render(sf::RenderWindow* window);

	bool isVisible();
	void setVisible(bool);
};