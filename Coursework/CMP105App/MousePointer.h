#pragma once

#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "SpriteContainer.h"

class MousePointer : public TreeNode, public IInputListener {
	SpriteContainer mouseSprite = SpriteContainer(255, "test_box");
public:
	MousePointer();

	void handleRawInputEvent(sf::Event* event) override;
};