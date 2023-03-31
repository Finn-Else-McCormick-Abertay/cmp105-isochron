#include "Sprite.h"

void Sprite::render(sf::RenderWindow* window) {
	window->draw(*this);
}