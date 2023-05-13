#include "SpriteContainer.h"

SpriteContainer::SpriteContainer(std::string textureIdentifier, float tileWidth, float tileHeight, int tileX, int tileY) : IRenderedObject(), ITickedObject() {
	setTexture(textureIdentifier);
	this->tileWidth = tileWidth;
	this->tileHeight = tileHeight;
	this->tileX = tileX;
	this->tileY = tileY;
	setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
	visible = true;
}
SpriteContainer::SpriteContainer(std::string textureIdentifier, float tileWidth, float tileHeight) : SpriteContainer::SpriteContainer(textureIdentifier, tileWidth, tileHeight, 0, 0) {}
SpriteContainer::SpriteContainer(std::string textureIdentifier) : SpriteContainer::SpriteContainer(textureIdentifier, 0, 0) {
	sf::Vector2u size = getTexture()->getSize();
	setTileDimensions(size.x, size.y);
}
SpriteContainer::SpriteContainer() : sf::Sprite(), IRenderedObject() {
	tileHeight = 0; tileWidth = 0; tileX = 0; tileY = 0; visible = false;
}


void SpriteContainer::setTexture(std::string textureIdentifier) {
	sf::Texture* texture = global::resourceManager->getTexture(textureIdentifier);
	if (texture != NULL) { sf::Sprite::setTexture(*texture); }
}

void SpriteContainer::setTileDimensions(float tileWidth, float tileHeight) {
	this->tileWidth = tileWidth;
	this->tileHeight = tileHeight;
	setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
}

void SpriteContainer::setTilePosition(int tileX, int tileY) {
	this->tileX = tileX;
	this->tileY = tileY;
	setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
}



void SpriteContainer::update(float delta) {
	TreeNode* parent = getParent();
	if (parent != NULL) {
		try { setPosition(((GameObject*)parent)->getPosition()); } catch (...) {}
	}
}

void SpriteContainer::render(sf::RenderWindow* window) {
	if (visible) { window->draw(*this); }
}


bool SpriteContainer::isVisible() { return visible; }
void SpriteContainer::setVisible(bool newVisible) { visible = newVisible; }

bool SpriteContainer::isObject() { return true; }