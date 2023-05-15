#include "Level.h"

void Level::init() {
	//camera.TreeNode::move(100, 200);
	//camera.setActive();

	square.addChild(&rectCollisionShape);
	square2.addChild(&rectCollisionShape2);
	slanted.addChild(&slantedCollisionShape);
	triangle.addChild(&triangleCollisionShape);

	square2.setPosition(400, 150);
	square2.rotate(38);
	slanted.setPosition(500, 350);
	triangle.setPosition(800, 200);
	triangle.rotate(-18);

	square.setCollisionLayer(CollisionLayer::Player);
	square.setMaskLayer(CollisionLayer::Ground);
	square.setMaskLayer(CollisionLayer::Enemy);
	square.setMaskLayer(CollisionLayer::Interactable);

	square2.setCollisionLayer(CollisionLayer::Ground);
	square2.setMaskLayer(CollisionLayer::Player);

	slanted.setCollisionLayer(CollisionLayer::Interactable);
	slanted.setMaskLayer(CollisionLayer::Player);

	triangle.setCollisionLayer(CollisionLayer::Enemy);
	triangle.setMaskLayer(CollisionLayer::Player);

	mouse.addChild(&square); square.setPosition(0,0);

	square.enableDebugRender(true, false);
	square2.enableDebugRender(true, false);
	slanted.enableDebugRender(true, false);
	triangle.enableDebugRender(true, false);
}

void Level::update() {
}