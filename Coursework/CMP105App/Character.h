#pragma once

#include "ObjectInterfaces.h"
#include "PhysicsBody.h"
#include "SpriteContainer.h"

class Character : public PhysicsBody, public IInputListener {
public:
	Character(float mass);
	Character();
};