#include "Level.h"

void Level::init() {
	spriteTexture.loadFromFile("gfx/MushroomTrans.png");
	sprite.setTexture(spriteTexture);
}