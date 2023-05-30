#include "Level.h"

Level::Level() {
	player.addChild(&camera);
	camera.setActive();

	groundBody.addChild(&groundShape); groundBody.addChild(&wallShape); groundBody.addChild(&wallShape2); groundBody.addChild(&slopeShape);
	groundShape.setPosition(0, 200); wallShape.setPosition(-400, 100); wallShape2.setPosition(400, 100); slopeShape.setPosition(200,130);
	groundBody.setCollisionLayer(CollisionLayer::Ground);

	groundBody.enableDebugRender(true);

	box.addChild(&boxShape); box.setPosition(180, 10); box.enableDebugRender(true);
	box.setCollisionLayer(CollisionLayer::Ground);
	box.setMaskLayer(CollisionLayer::Ground); box.setMaskLayer(CollisionLayer::Player);
}