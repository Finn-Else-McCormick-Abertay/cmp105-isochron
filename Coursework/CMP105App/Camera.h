#pragma once

#include "Global.h"
#include "ObjectInterfaces.h"
#include "TreeNode.h"
#include "SFML/Graphics.hpp"

class Camera : public TreeNode {
	sf::View view;

	void repinChildren();

public:
	Camera(sf::View view);

	void setActive();
};

