#include "Level.h"

void Level::init() {
	playerShape.setOrigin(40, 40);

	//mouse.addChild(&square); square.setPosition(0,0);
	dynamicBody.addChild(&playerShape);
	staticBody.addChild(&groundShape);

	dynamicBody.setCollisionLayer(CollisionLayer::Player);
	dynamicBody.setMaskLayer(CollisionLayer::Ground);
	staticBody.setCollisionLayer(CollisionLayer::Ground);

	dynamicBody.setPosition(400, 50);
	staticBody.setPosition(0,500);

	dynamicBody.enableDebugRender(true);
	staticBody.enableDebugRender(true);

	dynamicBody.applyForce(Vector2(10 * METRE_IN_PIXELS,400 * METRE_IN_PIXELS));
}

void Level::update(float deltaTime) {
}