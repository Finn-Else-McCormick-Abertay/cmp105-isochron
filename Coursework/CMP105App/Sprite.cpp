#include "Sprite.h"

void Sprite::render(sf::RenderWindow* window) {
	window->draw(*this);
}

void Sprite::setTexture(std::string textureIdentifier) {
	sf::Texture* texture = global::resourceManager->getTexture(textureIdentifier);
	if (texture != NULL) { sf::Sprite::setTexture(*texture); }
}