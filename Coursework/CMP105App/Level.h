#pragma once

#include "Global.h"

#include "Character.h"
#include "SpriteContainer.h"
#include "Camera.h"
#include "MousePointer.h"
#include "Collider.h"

#include "Debug.h"

class Level
{
public:
	//Camera camera;
	MousePointer mouse;
	//SpriteContainer sprite = SpriteContainer(100, "gfx/MushroomTrans.png"); //SpriteContainer sprite2 = SpriteContainer(50, "gfx/Mushroom.png");
	PhysicsBody dynamicBody = PhysicsBody(1,0,true);
	PhysicsBody staticBody = PhysicsBody(INFINITY,0,false);
	RectCollisionShape playerShape = RectCollisionShape(80, 80);
	RectCollisionShape groundShape = RectCollisionShape(1000, 80);
	//CollisionShape slantedCollisionShape = CollisionShape({ Vector2(0, 0), Vector2(0, 100), Vector2(100, 150), Vector2(100, 50) });
	//CollisionShape triangleCollisionShape = CollisionShape({ Vector2(0, 0), Vector2(0, 180), Vector2(180, 35) });
	//Collider square = Collider(0, 0);
	//Collider square2 = Collider(0, 0);
	//Collider slanted = Collider(0, 0);
	//Collider triangle = Collider(0, 0);
	void init();
	void update(float delta);
};