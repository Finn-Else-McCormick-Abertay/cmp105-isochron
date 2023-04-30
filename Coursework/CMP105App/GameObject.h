#pragma once

#include "Global.h"
#include "ObjectManager.h"
#include "TreeNode.h"

#include <SFML/Graphics.hpp>

class TickedObject {
public:
	TickedObject();
	~TickedObject();

	virtual void handleInputEvent(sf::Event* event);
	virtual void update(float delta);
};

class RenderedObject {
	int renderLayer;
public:
	RenderedObject(int renderLayer);
	RenderedObject();
	~RenderedObject();

	virtual void render(sf::RenderWindow* window);

	int getRenderLayer();
	void setRenderLayer(int renderLayer);
};

class GameObject : public TickedObject, public TreeNode, public sf::Transformable {
public:
	GameObject(TreeNode* parent);
	GameObject();
};