#include "NineRectContainer.h"

NineRectContainer::NineRectContainer(int renderLayer, std::string textureIdentifier,
									float left, float top, float width, float height, int texLeft, int texTop, int texWidth, int texHeight,
									int leftMargin, int topMargin, int rightMargin, int bottomMargin) : IRenderedObject(renderLayer,true) {
	setTexture(textureIdentifier);
	setTextureBounds(texLeft, texTop, texWidth, texHeight, leftMargin, topMargin, rightMargin, bottomMargin);
	setBounds(left, top, width, height);
	visible = true;
}
NineRectContainer::NineRectContainer(int renderLayer, std::string textureIdentifier, sf::FloatRect rect, sf::IntRect texRect,
	int leftMargin, int topMargin, int rightMargin, int bottomMargin) : NineRectContainer(renderLayer, textureIdentifier,
		rect.left, rect.top, rect.width, rect.height, texRect.left, texRect.top, texRect.width, texRect.height, leftMargin, topMargin, rightMargin, bottomMargin) {}
NineRectContainer::NineRectContainer() : IRenderedObject(0,true) { visible = false; }



void NineRectContainer::setBounds(float left, float top, float width, float height) { nineRect.setBounds(left, top, width, height); }
void NineRectContainer::setBounds(sf::FloatRect rect) { nineRect.setBounds(rect); }

void NineRectContainer::setTexture(std::string textureIdentifier) {
	sf::Texture* texture = global::resourceManager->getTexture(textureIdentifier);
	if (texture != nullptr) { nineRect.setTexture(*texture); }
}
void NineRectContainer::setTextureBounds(int left, int top, int width, int height, int leftMargin, int topMargin, int rightMargin, int bottomMargin) {
	leftMargin		= (leftMargin == -1)	? 0			 : leftMargin;
	topMargin		= (topMargin == -1)		? leftMargin : topMargin;
	rightMargin		= (rightMargin == -1)	? leftMargin : rightMargin;
	bottomMargin	= (bottomMargin == -1)	? topMargin  : bottomMargin;
	nineRect.setTextureBounds(left, top, width, height, leftMargin, topMargin, rightMargin, bottomMargin);
}
void NineRectContainer::setTextureBounds(sf::IntRect rect, int leftMargin, int topMargin, int rightMargin, int bottomMargin) {
	setTextureBounds(rect.left,rect.top,rect.width,rect.height,leftMargin,topMargin,rightMargin,bottomMargin);
}


void NineRectContainer::repinChildren() {
	TreeNode::repinChildren();
	nineRect.setPosition(getPosition());	nineRect.setRotation(getRotation());
	nineRect.setOrigin(getOrigin());		nineRect.setScale(getScale());
}


void NineRectContainer::render(sf::RenderWindow* window) { if (visible) { window->draw(nineRect); } }

bool NineRectContainer::isVisible() { return visible; };
void NineRectContainer::setVisible(bool newVisible) { visible = newVisible; };