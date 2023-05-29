#include "SpriteContainer.h"

SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, sf::Vector2u tileDimensions, sf::Vector2u tilePosition) : IRenderedObject(renderLayer) {
	setTexture(textureIdentifier); activeAnimation = nullptr;
	setTileDimensions(tileDimensions); setTilePosition(tilePosition);
}
SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, sf::Vector2u tileDimensions)
	: SpriteContainer(renderLayer, textureIdentifier, tileDimensions, sf::Vector2u()) {}

SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, unsigned int tileWidth, unsigned int tileHeight, unsigned int tileX, unsigned int tileY)
	: SpriteContainer(renderLayer,textureIdentifier,sf::Vector2u(tileWidth,tileHeight), sf::Vector2u(tileX,tileY)) {}
SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, unsigned int tileWidth, unsigned int tileHeight)
	: SpriteContainer(renderLayer, textureIdentifier, tileWidth, tileHeight, 0, 0) {}

SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier) : SpriteContainer::SpriteContainer(renderLayer, textureIdentifier, 0, 0) {
	setTileDimensions(sprite.getTexture()->getSize());
}

SpriteContainer::SpriteContainer(int renderLayer, std::string textureIdentifier, sf::Vector2u tileDimensions, const Animation::Data animationData, bool play)
	: SpriteContainer(renderLayer, textureIdentifier, tileDimensions) { setAnimation(animationData, play); }
SpriteContainer::SpriteContainer(int renderLayer, const Animation::Data animationData, bool play) : IRenderedObject(renderLayer) { setAnimation(animationData, play); }

SpriteContainer::SpriteContainer() { tileHeight = 0; tileWidth = 0; tileX = 0; tileY = 0; textureIdentifier = ""; activeAnimation = nullptr; }

SpriteContainer::~SpriteContainer() { if (activeAnimation != nullptr) { delete activeAnimation; } }



Animation* SpriteContainer::getAnimation() const { return activeAnimation; }
void SpriteContainer::setAnimation(const Animation::Data& animationData, bool play) {
	if (activeAnimation != nullptr) { delete activeAnimation; }
	activeAnimation = new Animation(animationData);

	if (animationData.hasTextureData) { setTexture(animationData.textureIdentifier); setTileDimensions(animationData.tileDimensions); }

	setTilePosition(activeAnimation->getFramePosition());
	if (play) { activeAnimation->play(); }
}


sf::FloatRect SpriteContainer::getBounds() const { return sprite.getLocalBounds(); }

void SpriteContainer::setTexture(std::string textureIdentifier) {
	if (this->textureIdentifier == textureIdentifier) { return; }

	this->textureIdentifier = textureIdentifier;
	sf::Texture* texture = global::resourceManager->getTexture(textureIdentifier);
	if (texture != nullptr) { sprite.setTexture(*texture); }
}

void SpriteContainer::setTileDimensions(int tileWidth, int tileHeight) {
	this->tileWidth = tileWidth, this->tileHeight = tileHeight; updateRect();
	setOrigin({ tileWidth / 2.f, tileHeight / 2.f });
}
void SpriteContainer::setTileDimensions(const Vector2& dimensions) { setTileDimensions((int)dimensions.x, (int)dimensions.y); }
void SpriteContainer::setTileDimensions(const sf::Vector2u& dimensions) { setTileDimensions(dimensions.x, dimensions.y); }

void SpriteContainer::setTilePosition(int tileX, int tileY) { this->tileX = tileX, this->tileY = tileY; updateRect(); }
void SpriteContainer::setTilePosition(const Vector2& tilePos) { setTilePosition((int)tilePos.x, (int)tilePos.y); }
void SpriteContainer::setTilePosition(const sf::Vector2u& tilePos) { setTilePosition(tilePos.x, tilePos.y); }

void SpriteContainer::updateRect() { sprite.setTextureRect(sf::IntRect(tileX * tileWidth, tileY * tileHeight, tileWidth, tileHeight)); }

void SpriteContainer::repinChildren() {
	TreeNode::repinChildren();
	sprite.setPosition(getPosition());	sprite.setRotation(getRotation());
	sprite.setOrigin(getOrigin());		sprite.setScale(getScale());
}

void SpriteContainer::setFlipped(bool flipped) { setScale(flipped ? -1.f:1.f,1.f); } // For pixel consistency's sake we're never scaling sprites anyway


void SpriteContainer::render(sf::RenderWindow* window) {
	if (isVisible()) {
		if (activeAnimation != nullptr) { setTilePosition(activeAnimation->getFramePosition()); }
		window->draw(sprite);
	}
}