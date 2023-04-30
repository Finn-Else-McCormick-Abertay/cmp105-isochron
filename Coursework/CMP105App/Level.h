#pragma once

#include "Global.h"

#include "Character.h"
#include "SpriteContainer.h"
#include "MousePointer.h"

class Level
{
public:
	MousePointer mouse;
	SpriteContainer sprite;
	Character character;
	void init();
};

