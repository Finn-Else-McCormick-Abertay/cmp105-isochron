#pragma once

#include "PhysicsObject.h"
#include "SpriteContainer.h"

class Character : public PhysicsObject {
public:
	Character(float mass);
	Character();

	void handleInput(sf::Event* event);
	void update(float delta);
};