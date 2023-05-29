#pragma once
#include "Global.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"

#include <SFML/Graphics.hpp>
#include "Animation.h"

#include <string>
#include "Vector2.h"

class SpriteContainer : public TreeNode, public IRenderedObject {
	sf::Sprite sprite; std::string textureIdentifier;

	int tileWidth, tileHeight;
	int tileX, tileY;

	void updateRect();
	void repinChildren() override;

	Animation* activeAnimation;

public:
	SpriteContainer(int renderLayer, std::string textureIdentifier, sf::Vector2u tileDimensions, const Animation::Data animationData, bool play = false);
	SpriteContainer(int renderLayer, const Animation::Data animationData, bool play = false);
	SpriteContainer(int renderLayer, std::string textureIdentifier, sf::Vector2u tileDimensions, sf::Vector2u tilePosition);
	SpriteContainer(int renderLayer, std::string textureIdentifier, sf::Vector2u tileDimensions);
	SpriteContainer(int renderLayer, std::string textureIdentifier, unsigned int tileWidth, unsigned int tileHeight, unsigned int tileX, unsigned int tileY);
	SpriteContainer(int renderLayer, std::string textureIdentifier, unsigned int tileWidth, unsigned int tileHeight);
	SpriteContainer(int renderLayer, std::string textureIdentifier);
	SpriteContainer();
	~SpriteContainer();

	sf::FloatRect getBounds() const;

	void setTexture(std::string textureIdentifier);
	void setTileDimensions(int tileWidth, int tileHeight);
	void setTileDimensions(const Vector2& dimensions);
	void setTileDimensions(const sf::Vector2u& dimensions);
	void setTilePosition(int tileX, int tileY);
	void setTilePosition(const Vector2& tilePos);
	void setTilePosition(const sf::Vector2u& tilePos);

	Animation* getAnimation() const;
	void setAnimation(const Animation::Data& animationData, bool play = true);

	void setFlipped(bool);

	void render(sf::RenderWindow* window) override;
};