#include "Level.h"

void Level::init() {
	sprite = SpriteContainer("gfx/MushroomTrans.png");
	character = Character();
	character.addChild(&sprite);
	//character.applyForce(Vector2(2000, 2000));
}