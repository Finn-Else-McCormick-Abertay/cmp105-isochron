#pragma once

#include "Global.h"

#include "Player.h"
#include "SpriteContainer.h"
#include "Camera.h"
#include "MousePointer.h"
#include "Collider.h"

#include "Debug.h"

class Level
{
public:
	int cameraScale = 60;
	Camera camera = Camera(sf::View(Vector2(),Vector2(16 * cameraScale, 9 * cameraScale)));
	MousePointer mouse;
	SpriteContainer sprite = SpriteContainer(100, "test_box");
	SpriteContainer referenceSprite = SpriteContainer(100, "test_box");
	Player dynamicBody;
	PhysicsBody groundBody = PhysicsBody(INFINITY,0,1,false); PhysicsBody wallBody = PhysicsBody(INFINITY, 0, 1, false); PhysicsBody wallBody2 = PhysicsBody(INFINITY, 0, 1, false);
	RectCollisionShape playerShape = RectCollisionShape(sprite.getBounds());
	RectCollisionShape groundShape = RectCollisionShape(1000, 80);
	RectCollisionShape wallShape = RectCollisionShape(80, 300);
	RectCollisionShape wallShape2 = RectCollisionShape(80, 300);
	//CollisionShape slantedCollisionShape = CollisionShape({ Vector2(0, 0), Vector2(0, 100), Vector2(100, 150), Vector2(100, 50) });
	//CollisionShape triangleCollisionShape = CollisionShape({ Vector2(0, 0), Vector2(0, 180), Vector2(180, 35) });
	//Collider square = Collider(0, 0);
	//Collider square2 = Collider(0, 0);
	//Collider slanted = Collider(0, 0);
	//Collider triangle = Collider(0, 0);
	void init();
};