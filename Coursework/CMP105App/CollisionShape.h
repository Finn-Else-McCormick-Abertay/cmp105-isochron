#pragma once

#include "TreeNode.h"
#include "ObjectInterfaces.h"

#include <utility>
#include "Util.h"

#include "Debug.h"

class CollisionShape : public TreeNode, public sf::Drawable, public IRenderedObject {
	sf::VertexArray vertices; sf::Color color;
	void draw(sf::RenderTarget& target, sf::RenderStates states) const;

	bool renderShape; bool renderDebug;

protected:
	std::vector<Vector2> points;

public:
	CollisionShape();
	CollisionShape(std::vector<Vector2> points);

	std::vector<Vector2> getPoints() const;
	std::vector<Vector2> getEdges() const;
	std::vector<Vector2> getNormals() const;
	virtual std::vector<Vector2> getAxes() const;

	std::pair<bool, Vector2> intersects(const CollisionShape& shape);

	void render(sf::RenderWindow* window);

	void enableShapeRender(bool enable = true);
	void enableDebugRender(bool enable = true);
};

class RectCollisionShape : public CollisionShape {
public:
	RectCollisionShape();
	RectCollisionShape(float left, float top, float width, float height);
	RectCollisionShape(float width, float height);
	RectCollisionShape(sf::FloatRect rect);

	std::vector<Vector2> getAxes() const;
};