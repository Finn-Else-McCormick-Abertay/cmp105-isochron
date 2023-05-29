#include "Level.h"

void Level::init() {
	player.addChild(&camera);
	camera.setActive();

	groundBody.addChild(&groundShape);
	wallBody.addChild(&wallShape); wallBody2.addChild(&wallShape2); slopeBody.addChild(&slopeShape);
	groundBody.setPosition(0, 200);
	wallBody.setPosition(-400, 100); wallBody2.setPosition(400, 100); slopeBody.setPosition(200,130);
	groundBody.setCollisionLayer(CollisionLayer::Ground);
	wallBody.setCollisionLayer(CollisionLayer::Ground); wallBody2.setCollisionLayer(CollisionLayer::Ground);
	slopeBody.setCollisionLayer(CollisionLayer::Ground);

	groundBody.enableDebugRender(true);
	wallBody.enableDebugRender(true); wallBody2.enableDebugRender(true); slopeBody.enableDebugRender(true);

	box.addChild(&boxShape);
	box.setPosition(180, 10);
	box.enableDebugRender(true);
	box.setCollisionLayer(CollisionLayer::Ground);
	box.setMaskLayer(CollisionLayer::Ground); box.setMaskLayer(CollisionLayer::Player);
}