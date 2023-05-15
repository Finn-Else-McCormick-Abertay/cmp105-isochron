#pragma once

#include "Global.h"
#include "ObjectInterfaces.h"
#include "TreeNode.h"
#include "SFML/Graphics.hpp"

class Camera : public TreeNode, /*public ITickedObject,*/ public sf::View {
public:
	Camera(bool active);
	Camera();

	void setActive();
};

