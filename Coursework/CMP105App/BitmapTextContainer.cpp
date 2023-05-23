#include "BitmapTextContainer.h"

BitmapTextContainer::BitmapTextContainer(int renderLayer, BitmapText text) : IRenderedObject(renderLayer, true) { this->text = text; }
BitmapTextContainer::BitmapTextContainer() : IRenderedObject(0,true) {}

void BitmapTextContainer::repinChildren() {
	TreeNode::repinChildren();
	text.setPosition(getPosition()); text.setRotation(getRotation()); text.setScale(getScale());
}

void BitmapTextContainer::render(sf::RenderWindow* window) { if (isVisible()) { window->draw(text); } }

void BitmapTextContainer::setText(std::string s) { text.setText(s); }