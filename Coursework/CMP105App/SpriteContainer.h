#pragma once
#include "Global.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"

#include <SFML/Graphics.hpp>
#include <string>
#include "Vector2.h"

class SpriteContainer : public TreeNode, public IRenderedObject {
	sf::Sprite sprite;

	int tileWidth, tileHeight;
	int tileX, tileY;
	bool visible;

	void repinChildren() override;

public:

	SpriteContainer(int renderLayer, std::string textureIdentifier, int tileWidth, int tileHeight, int tileX, int tileY);
	SpriteContainer(int renderLayer, std::string textureIdentifier, int tileWidth, int tileHeight);
	SpriteContainer(int renderLayer, std::string textureIdentifier);
	SpriteContainer();

	sf::FloatRect getBounds() const;

	void setTexture(std::string textureIdentifier);
	void setTileDimensions(int tileWidth, int tileHeight);
	void setTileDimensions(const Vector2& dimensions);
	void setTilePosition(int tileX, int tileY);
	void setTilePosition(const Vector2& tilePos);

	void render(sf::RenderWindow* window) override;

	bool isVisible();
	void setVisible(bool);
};