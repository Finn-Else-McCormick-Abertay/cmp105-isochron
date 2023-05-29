#pragma once

#include "TreeNode.h"
#include "ObjectInterfaces.h"

#include <utility>
#include "Util.h"

#include "Debug.h"

struct CollisionInfo {
	bool hasCollided;
	Vector2 normal; //std::vector<Vector2> points;
	float depth;
	CollisionLayer layer;

	CollisionInfo(bool collided, Vector2 normal, float depth);
};

struct Range { float min, max; };

class CollisionShape : public TreeNode, public sf::Drawable, public IRenderedObject {
	sf::VertexArray vertices; sf::Color color;
	void draw(sf::RenderTarget& target, sf::RenderStates states) const;

	bool renderShape; bool renderDebug;

protected:
	std::vector<Vector2> points;

	Range getPointProjectionRange(const std::vector<Vector2>& points, const Vector2& axis) const;
	std::pair<bool, std::pair<Vector2, float>> getIntersection(const std::vector<Vector2>& points,
		const std::vector<Vector2>& otherPoints, const std::vector<Vector2>& axes, const std::vector<Vector2>& otherAxes, const Vector2& direction) const;

public:
	CollisionShape();
	CollisionShape(std::vector<Vector2> points);

	std::vector<Vector2> getPoints() const;
	std::vector<Vector2> getEdges() const;
	std::vector<Vector2> getNormals() const;
	// Get potential axes of intersection (just an alias for getNormals unless overridden)
	virtual std::vector<Vector2> getAxes() const;

	sf::FloatRect getBoundingBox() const;

	void setPoints(std::vector<Vector2> newPoints);

	//struct SignificantEdgeInfo { std::pair<Vector2,Vector2> edge; float absoluteDifference; std::pair<Vector2, Vector2> adjacentEdges[2]; };
	//SignificantEdgeInfo getSignificantEdge(Vector2 normal) const;

	CollisionInfo intersects(const CollisionShape& shape, const Vector2& relativeVelocity);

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