#include "Level.h"

void Level::init() {
	sprite2.move(50, 50);
	character.addChild(&sprite);
	//character.applyForce(Vector2(2000, 2000));
}