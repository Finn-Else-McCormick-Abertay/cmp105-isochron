#pragma once

#include "GameObject.h"
#include "SpriteContainer.h"

/* The mouse is actually drawn from the SpriteContainer, but this still has to be a RenderedObject
   to give us access to the render function, to show and hide the system mouse cursor */

class MousePointer : public GameObject, public IRenderedObject {
	SpriteContainer mouseSprite;
	bool hideDefaultCursor = true;
public:
	MousePointer();

	void handleInputEvent(sf::Event* event);
	void render(sf::RenderWindow* window);
};