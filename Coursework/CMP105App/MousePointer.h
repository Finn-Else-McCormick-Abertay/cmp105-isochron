#pragma once

#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "SpriteContainer.h"

class MousePointer : public TreeNode, public IInputListener {
	SpriteContainer mouseSprite = SpriteContainer(255,TextureIdentifier::ui,6,9);
public:
	MousePointer();

	void handleRawInputEvent(sf::Event* event) override;
};