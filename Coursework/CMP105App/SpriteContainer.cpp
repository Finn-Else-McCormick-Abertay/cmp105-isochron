#include "SpriteContainer.h"

SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, int tileWidth, int tileHeight, int tileX, int tileY) : IRenderedObject(renderLayer) {
	setTexture(textureIdentifier);
	this->tileWidth = tileWidth;
	this->tileHeight = tileHeight;
	this->tileX = tileX;
	this->tileY = tileY;
	sprite.setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
	visible = true;
}
SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, int tileWidth, int tileHeight) : SpriteContainer::SpriteContainer(renderLayer, textureIdentifier, tileWidth, tileHeight, 0, 0) {}
SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier) : SpriteContainer::SpriteContainer(renderLayer, textureIdentifier, 0, 0) {
	sf::Vector2u size = sprite.getTexture()->getSize();
	setTileDimensions(size.x, size.y);
}
SpriteContainer::SpriteContainer() : IRenderedObject() {
	tileHeight = 0; tileWidth = 0; tileX = 0; tileY = 0; visible = false;
}



sf::FloatRect SpriteContainer::getBounds() const { return sprite.getLocalBounds(); }



void SpriteContainer::setTexture(std::string textureIdentifier) {
	sf::Texture* texture = global::resourceManager->getTexture(textureIdentifier);
	if (texture != nullptr) { sprite.setTexture(*texture); }
	sf::FloatRect spriteBounds = sprite.getLocalBounds();
	setOrigin({-spriteBounds.left + spriteBounds.width / 2, -spriteBounds.top + spriteBounds.height / 2});
}

void SpriteContainer::setTileDimensions(int tileWidth, int tileHeight) {
	this->tileWidth = tileWidth;
	this->tileHeight = tileHeight;
	sprite.setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
}
void SpriteContainer::setTileDimensions(const Vector2& dimensions) { setTileDimensions((int)dimensions.x, (int)dimensions.y); }

void SpriteContainer::setTilePosition(int tileX, int tileY) {
	this->tileX = tileX;
	this->tileY = tileY;
	sprite.setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight));
}
void SpriteContainer::setTilePosition(const Vector2& tilePos) { setTilePosition((int)tilePos.x, (int)tilePos.y); }

void SpriteContainer::repinChildren() {
	TreeNode::repinChildren();
	sprite.setPosition(getPosition());	sprite.setRotation(getRotation());
	sprite.setOrigin(getOrigin());		sprite.setScale(getScale());
}


void SpriteContainer::render(sf::RenderWindow* window) { if (visible) { window->draw(sprite); } }


bool SpriteContainer::isVisible() { return visible; }
void SpriteContainer::setVisible(bool newVisible) { visible = newVisible; }