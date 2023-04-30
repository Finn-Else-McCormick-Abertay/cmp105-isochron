#pragma once

#include "GameObject.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <unordered_set>

class TickedObject;
class RenderedObject;

class ObjectManager {
	std::unordered_set<TickedObject*> tickedObjects;

	static const int MAX_RENDER_LAYER = 1000;
	std::unordered_set<RenderedObject*> renderOrder[MAX_RENDER_LAYER];

public:
	void tickRegisterObject(TickedObject* object);
	void tickDeregisterObject(TickedObject* object);

	void renderRegisterObject(RenderedObject* object, int renderLayer);
	void renderDeregisterObject(RenderedObject* object, int renderLayer);

	// Calls handleInputEvent on all ticked objects
	void handleInputEvent(sf::Event* event);

	// Calls update on all ticked objects
	void process(float deltaTime);

	// Calls render on all ticked objects
	void render(sf::RenderWindow* window);
};

