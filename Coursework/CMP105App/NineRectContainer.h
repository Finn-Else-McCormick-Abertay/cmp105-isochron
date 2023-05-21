#pragma once

#include "Global.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"

#include "NineRect.h"

class NineRectContainer : public TreeNode, public IRenderedObject {
	NineRect nineRect;
	bool visible;

protected: void repinChildren() override;
public:
	NineRectContainer(int renderLayer, std::string textureIdentifier, float left, float top, float width, float height, int texLeft, int texTop, int texWidth, int texHeight, int leftMargin = -1, int topMargin = -1, int rightMargin = -1, int bottomMargin = -1);
	NineRectContainer(int renderLayer, std::string textureIdentifier, sf::FloatRect, sf::IntRect, int leftMargin=-1, int topMargin=-1, int rightMargin=-1, int bottomMargin=-1);
	NineRectContainer();

	virtual void setBounds(float left, float top, float width, float height);
	virtual void setBounds(sf::FloatRect);

	void setTexture(std::string textureIdentifier);
	void setTextureBounds(int left, int top, int width, int height, int leftMargin = -1, int topMargin = -1, int rightMargin = -1, int bottomMargin = -1);
	void setTextureBounds(sf::IntRect, int leftMargin = -1, int topMargin = -1, int rightMargin = -1, int bottomMargin = -1);

	void render(sf::RenderWindow* window);

	bool isVisible();
	void setVisible(bool);
};