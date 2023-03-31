#include "Level.h"

void Level::init() {
	sprite1.setTexture("gfx/MushroomTrans.png");
	sprite2.setTexture("gfx/MushroomTrans.png");

	sprite1.setTextureRect(sf::IntRect(0, 0, 64, 64));
	sprite2.setTextureRect(sf::IntRect(64, 64, 128, 128));

	sprite1.setPosition(64,64);
	sprite2.setPosition(128, 128);
}