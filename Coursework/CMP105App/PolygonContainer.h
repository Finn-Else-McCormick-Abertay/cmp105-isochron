#pragma once

#include "ObjectInterfaces.h"
#include "TreeNode.h"

#include "SFML/Graphics.hpp"

#include <vector>

class PolygonContainer : public sf::VertexArray, public TreeNode, public IRenderedObject {
	bool visible;

public:
	PolygonContainer(int renderLayer, const sf::VertexArray&, bool overlay = false);
	PolygonContainer(int renderLayer, const std::vector<sf::Vertex>&, bool overlay = false);
	PolygonContainer();

	void render(sf::RenderWindow* window);

	bool isVisible();
	void setVisible(bool);
};