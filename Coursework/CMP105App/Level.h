#pragma once

#include "Global.h"

#include "Character.h"
#include "SpriteContainer.h"
#include "MousePointer.h"
#include "Collider.h"

class Level
{
public:
	MousePointer mouse;
	SpriteContainer sprite = SpriteContainer(100, "gfx/MushroomTrans.png"); SpriteContainer sprite2 = SpriteContainer(50, "gfx/Mushroom.png");
	Character character;
	Collider collider;
	void init();
};