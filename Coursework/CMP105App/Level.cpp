#include "Level.h"

void Level::init() {
	sprite = SpriteContainer("gfx/MushroomTrans.png");
	character = Character();
	character.addChild(&sprite);
	//character.applyImpulse(Vector2(20000, 20000));
	character.applyForce(Vector2(20, 20));
}