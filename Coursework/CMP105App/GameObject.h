#pragma once

#include "ObjectInterfaces.h"
#include "TreeNode.h"

#include <SFML/Graphics.hpp>

class GameObject : public ITickedObject, public TreeNode, public sf::Transformable {
public:
	GameObject(TreeNode* parent);
	GameObject();

	void update(float delta);

	void moveToParentPosition(); // REMEMBER TO ADD OFFSETS TO THIS

	bool isObject();
};