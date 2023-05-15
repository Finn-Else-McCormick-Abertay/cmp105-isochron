#pragma once

#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "SpriteContainer.h"

/* The mouse is actually drawn from the SpriteContainer, but this still has to be a RenderedObject
   to give us access to the render function so we can show and hide the system mouse cursor */

class MousePointer : public TreeNode, public IInputListener, public IRenderedObject {
	SpriteContainer mouseSprite = SpriteContainer(255, "gfx/Mushroom.png");
	bool hideDefaultCursor = true;
public:
	MousePointer();

	void handleInputEvent(sf::Event* event);
	void render(sf::RenderWindow* window);
};