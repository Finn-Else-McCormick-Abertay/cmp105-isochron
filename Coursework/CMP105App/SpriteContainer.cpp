#include "SpriteContainer.h"

SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, float tileWidth, float tileHeight, int tileX, int tileY) : IRenderedObject(renderLayer), GameObject() {
	setTexture(textureIdentifier);
	this->tileWidth = tileWidth;
	this->tileHeight = tileHeight;
	this->tileX = tileX;
	this->tileY = tileY;
	sprite.setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
	visible = true;
}
SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, float tileWidth, float tileHeight) : SpriteContainer::SpriteContainer(renderLayer, textureIdentifier, tileWidth, tileHeight, 0, 0) {}
SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier) : SpriteContainer::SpriteContainer(renderLayer, textureIdentifier, 0, 0) {
	sf::Vector2u size = sprite.getTexture()->getSize();
	setTileDimensions(size.x, size.y);
}
SpriteContainer::SpriteContainer() : IRenderedObject(), GameObject() {
	tileHeight = 0; tileWidth = 0; tileX = 0; tileY = 0; visible = false;
}


void SpriteContainer::setTexture(std::string textureIdentifier) {
	sf::Texture* texture = global::resourceManager->getTexture(textureIdentifier);
	if (texture != NULL) { sprite.setTexture(*texture); }
}

void SpriteContainer::setTileDimensions(float tileWidth, float tileHeight) {
	this->tileWidth = tileWidth;
	this->tileHeight = tileHeight;
	sprite.setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
}
void SpriteContainer::setTileDimensions(const Vector2& dimensions) { setTileDimensions(dimensions.x, dimensions.y); }

void SpriteContainer::setTilePosition(int tileX, int tileY) {
	this->tileX = tileX;
	this->tileY = tileY;
	sprite.setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
}
void SpriteContainer::setTilePosition(const Vector2& tilePos) { setTilePosition(tilePos.x, tilePos.y); }



void SpriteContainer::update(float delta) {
}

void SpriteContainer::render(sf::RenderWindow* window) {
	sprite.setPosition(getPosition());
	sprite.setOrigin(getOrigin());
	sprite.setRotation(getRotation());
	sprite.setScale(getScale());
	if (visible) { window->draw(sprite); }
}


bool SpriteContainer::isVisible() { return visible; }
void SpriteContainer::setVisible(bool newVisible) { visible = newVisible; }