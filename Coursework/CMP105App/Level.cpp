#include "Level.h"

void Level::init() {

	dynamicBody.addChild(&playerShape); dynamicBody.addChild(&camera);
	dynamicBody.setPosition(50, 0);
	camera.setActive();
	dynamicBody.setCollisionLayer(CollisionLayer::Player); dynamicBody.setMaskLayer(CollisionLayer::Ground);
	dynamicBody.enableDebugRender(true);

	dynamicBody.applyForce(Vector2(10 * METRE_IN_PIXELS, 400 * METRE_IN_PIXELS));

	groundBody.addChild(&groundShape);
	wallBody.addChild(&wallShape); wallBody2.addChild(&wallShape2); slopeBody.addChild(&slopeShape);
	groundBody.setPosition(0, 200);
	wallBody.setPosition(-400, 100); wallBody2.setPosition(400, 100); slopeBody.setPosition(200,135);
	groundBody.setCollisionLayer(CollisionLayer::Ground);
	wallBody.setCollisionLayer(CollisionLayer::Ground); wallBody2.setCollisionLayer(CollisionLayer::Ground);
	slopeBody.setCollisionLayer(CollisionLayer::Ground);

	groundBody.enableDebugRender(true);
	wallBody.enableDebugRender(true); wallBody2.enableDebugRender(true); slopeBody.enableDebugRender(true);
}