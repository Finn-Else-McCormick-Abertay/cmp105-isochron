#pragma once

#include "Global.h"

#include <SFML/Graphics.hpp>
#include "Identifier.h"
#include "ObjectTicker.h"

class GameObject : public sf::Transformable {
	Identifier id;
public:
	GameObject();
	~GameObject();

	virtual void handleInputEvent(sf::Event* event);
	virtual void update(float delta);
	virtual void physicsUpdate(float delta);
	virtual void render(sf::RenderWindow* window);

	int getId();
};