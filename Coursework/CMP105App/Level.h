#pragma once

#include "Global.h"

#include "Player.h"
#include "SpriteContainer.h"
#include "PauseMenu.h"
#include "Camera.h"
#include "MousePointer.h"
#include "Collider.h"

#include "Debug.h"

class Level
{
public:
	int cameraScale = 25;
	Camera camera = Camera(sf::View(Vector2(),Vector2(16 * cameraScale, 9 * cameraScale)));
	//SpriteContainer sprite = SpriteContainer(100,TextureIdentifier::testBox,8,8);
	Player dynamicBody;
	PhysicsBody groundBody = PhysicsBody(INFINITY,0,1,false);
	PhysicsBody wallBody = PhysicsBody(INFINITY, 0, 1, false); PhysicsBody wallBody2 = PhysicsBody(INFINITY, 0, 1, false);
	PhysicsBody slopeBody = PhysicsBody(INFINITY, 0, 1, false);
	RectCollisionShape playerShape = RectCollisionShape(8,13);
	RectCollisionShape groundShape = RectCollisionShape(1000, 80);
	RectCollisionShape wallShape = RectCollisionShape(80, 300);
	RectCollisionShape wallShape2 = RectCollisionShape(80, 300);
	CollisionShape slopeShape = CollisionShape({ {0.f,0.f},{0.f,30.f},{-80.f,30.f} });

	PauseListener pauseListener;

	void init();
};