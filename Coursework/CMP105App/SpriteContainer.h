#pragma once
#include "Global.h"
#include "GameObject.h" //??
#include "TreeNode.h"

#include <SFML/Graphics.hpp>
#include <string>

class SpriteContainer : public TreeNode, public ITickedObject, public IRenderedObject, public sf::Sprite {
	float tileWidth, tileHeight;
	int tileX, tileY;
	bool visible;
public:

	SpriteContainer(std::string textureIdentifier, float tileWidth, float tileHeight, int tileX, int tileY);
	SpriteContainer(std::string textureIdentifier, float tileWidth, float tileHeight);
	SpriteContainer(std::string textureIdentifier);
	SpriteContainer();

	void setTexture(std::string textureIdentifier);
	void setTileDimensions(float tileWidth, float tileHeight);
	void setTilePosition(int tileX, int tileY);

	void update(float delta);
	void render(sf::RenderWindow* window);

	bool isVisible();
	void setVisible(bool);

	bool isObject();
};