#pragma once

#include "GameObject.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <unordered_set>

class GameObject;

class ObjectManager {
	std::unordered_set<GameObject*> tickedObjects;

public:
	void registerObject(GameObject* object);
	void deregisterObject(GameObject* object);

	// Calls handleInputEvent on all ticked objects
	void handleInputEvent(sf::Event* event);

	// Calls update on all ticked objects
	void process(float deltaTime);

	// Calls render on all ticked objects
	void render(sf::RenderWindow* window);
};

