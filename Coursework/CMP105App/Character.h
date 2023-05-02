#pragma once

#include "ObjectInterfaces.h"
#include "DynamicBody.h"
#include "SpriteContainer.h"

class Character : public DynamicBody, public IInputListener {
public:
	Character(float mass);
	Character();

	void handleInputEvent(sf::Event* event);
	void update(float delta);
};