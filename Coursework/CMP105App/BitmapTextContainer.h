#pragma once

#include "TreeNode.h"
#include "BitmapText.h"

class BitmapTextContainer : public TreeNode, public IRenderedObject {
	BitmapText text;

	void repinChildren() override;

public:
	BitmapTextContainer(int renderLayer, BitmapText);
	BitmapTextContainer();

	void render(sf::RenderWindow* window) override;

	void setText(std::string);
};