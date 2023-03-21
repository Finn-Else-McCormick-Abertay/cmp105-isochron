#pragma once

#include <map>
#include <SFML/Graphics/RenderWindow.hpp>
#include "GameObject.h"

class GameObject; // Required to avoid circular dependency

class ObjectTicker { // There's probably a better name for this class but I couldn't think of one
	std::map<int, GameObject*> tickedObjects;

public:
	ObjectTicker();

	void registerObject(GameObject* object);
	void unregisterObject(GameObject* object);

	// Calls handleInputEvent on all ticked objects
	void handleInputEvent(sf::Event* event);

	// Calls update on all ticked objects
	void process(float deltaTime);

	// Calls physicsUpdate on all ticked objects
	void physicsProcess(float deltaTime);

	// Calls render on all ticked objects
	void render(sf::RenderWindow* window);
};

