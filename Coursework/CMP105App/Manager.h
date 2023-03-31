#pragma once

#include <map>
#include <SFML/Graphics/RenderWindow.hpp>
#include "GameObject.h"

class GameObject; // Required to avoid circular dependency

class Manager {
	std::map<int, GameObject*> tickedObjects;

public:
	Manager();

	void registerObject(GameObject* object);
	void deregisterObject(GameObject* object);

	// Calls handleInputEvent on all ticked objects
	void handleInputEvent(sf::Event* event);

	// Calls update on all ticked objects
	void process(float deltaTime);

	// Calls render on all ticked objects
	void render(sf::RenderWindow* window);
};

