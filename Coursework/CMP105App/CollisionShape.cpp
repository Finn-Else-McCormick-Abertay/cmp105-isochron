#include "CollisionShape.h"

CollisionInfo::CollisionInfo(bool collided, Vector2 normal, float depth) {
	this->hasCollided = collided;
	this->normal = normal.normalised();
	this->depth = depth;
	layer = CollisionLayer::Default;
}


CollisionShape::CollisionShape() { vertices.setPrimitiveType(sf::LineStrip); renderShape = false; renderDebug = false; }
CollisionShape::CollisionShape(std::vector<Vector2> points) : CollisionShape() { setPoints(points); }

void CollisionShape::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	states.transform = getTransform();
	target.draw(vertices, states);
}


void CollisionShape::setPoints(std::vector<Vector2> newPoints) {
	points = newPoints;

	vertices.clear(); vertices.resize(points.size());
	for (Vector2& point : points) { vertices.append({ point, sf::Color::Black }); } vertices.append({ points[0], sf::Color::Black }); // Create polygon for drawing
}


std::vector<Vector2> CollisionShape::getPoints() const {
	std::vector<Vector2> worldspacePoints; const sf::Transform& transform = getTransform();
	for (const Vector2& point : points) { worldspacePoints.push_back(transform.transformPoint(point)); }
	return worldspacePoints;
}

std::vector<Vector2> CollisionShape::getEdges() const {
	std::vector<Vector2> edges;
	std::vector<Vector2> worldspacePoints = getPoints();
	for (int i = 0; i < worldspacePoints.size(); i++) {
		Vector2 thisPoint = worldspacePoints[i];
		int nextIndex = i + 1; if (nextIndex >= worldspacePoints.size()) { nextIndex = 0; }
		Vector2 nextPoint = worldspacePoints[nextIndex];

		Vector2 edge = nextPoint - thisPoint;
		edges.push_back(edge);
	}
	return edges;
}
std::vector<Vector2> CollisionShape::getNormals() const {
	std::vector<Vector2> edges = getEdges();
	std::vector<Vector2> normals;
	for (Vector2& edge : edges) { normals.push_back(Vector2(edge.y, -edge.x).normalised()); }
	return normals;
}
std::vector<Vector2> CollisionShape::getAxes() const { return getNormals(); }

sf::FloatRect CollisionShape::getBoundingBox() const {
	float minX = INFINITY, maxX = -INFINITY; float minY = INFINITY, maxY = -INFINITY;
	for (Vector2& point : getPoints()) { minX = std::min(minX, point.x); minY = std::min(minY, point.y); }
	return sf::FloatRect(minX,minY,maxX-minX,maxY-minY);
}

/*
CollisionShape::SignificantEdgeInfo CollisionShape::getSignificantEdge(Vector2 normal) const {
	int furthestPointIndex = 0; float furthestDistance = -INFINITY;

	std::vector<Vector2> worldspacePoints = getPoints();
	for (int i = 0; i < worldspacePoints.size(); i++) {
		float distance = worldspacePoints.at(i).dot(normal); // Distance of point along normal
		if (distance > furthestDistance) { furthestPointIndex = i; furthestDistance = distance; }
	}
	int prevPointIndex = furthestPointIndex - 1; if (prevPointIndex < 0) { prevPointIndex += worldspacePoints.size(); }
	int nextPointIndex = furthestPointIndex + 1; if (nextPointIndex >= worldspacePoints.size()) { nextPointIndex -= worldspacePoints.size(); }
	Vector2 furthestPoint = worldspacePoints.at(furthestPointIndex), prevPoint = worldspacePoints.at(prevPointIndex), nextPoint = worldspacePoints.at(nextPointIndex);

	std::pair<Vector2,Vector2> significantEdge; float significantAbsoluteDifference = -INFINITY;
	std::pair<Vector2,Vector2> significiantAdjacentEdges[2];

	std::vector<std::pair<int, int>> pointContainingEdgeIndicies = { {furthestPointIndex,prevPointIndex}, {nextPointIndex,furthestPointIndex} };

	for (std::pair<int, int>& indices : pointContainingEdgeIndicies) {
		std::pair<Vector2, Vector2> edge = { worldspacePoints.at(indices.first),worldspacePoints.at(indices.second) };
		Vector2 edgeVector = edge.first - edge.second;
		Vector2 edgeNormal = Vector2(-edgeVector.y, edgeVector.x).normalised();

		// The dot of two normalised vectors is the difference in radians between their angles
		// (I'm using this instead of the angleTo function I made for Vector2 because the absolute value doesn't get mangled like it does with degrees)
		float absoluteRadianDifference = abs(normal.dot(edgeNormal)); // Significant edge has the normal closest to parallel with the collision normal
		if (absoluteRadianDifference > significantAbsoluteDifference) {
			significantEdge = edge;
			significantAbsoluteDifference = absoluteRadianDifference;

			int prevIndex = indices.second - 1; if (prevIndex < 0) { prevIndex += worldspacePoints.size(); }
			int nextIndex = indices.first + 1; if (nextIndex >= worldspacePoints.size()) { nextIndex -= worldspacePoints.size(); }
			significiantAdjacentEdges[0] = { worldspacePoints.at(prevIndex), worldspacePoints.at(indices.second) };
			significiantAdjacentEdges[1] = { worldspacePoints.at(indices.first), worldspacePoints.at(nextIndex) };
		}
	}

	SignificantEdgeInfo info;
	info.edge = significantEdge;
	info.absoluteDifference = significantAbsoluteDifference;
	info.adjacentEdges[0] = significiantAdjacentEdges[0];
	info.adjacentEdges[1] = significiantAdjacentEdges[1];

	return info;
}
*/


Range CollisionShape::getPointProjectionRange(const std::vector<Vector2>& points, const Vector2& axis) const {
	Range range = { INFINITY,-INFINITY };
	for (const Vector2& point : points) {
		float distance = point.dot(axis); // Get position of point along axis as scalar value

		range.min = std::min(range.min, distance); // Get furthest left point on the line (for given shape)
		range.max = std::max(range.max, distance); // Get furthest right point on the line (for given shape)
	}
	return range;
}

std::pair<bool,std::pair<Vector2,float>> CollisionShape::getIntersection(const std::vector<Vector2>& points, const std::vector<Vector2>& otherPoints,
						const std::vector<Vector2>& axes, const std::vector<Vector2>& otherAxes, const Vector2& direction) const {
	std::vector<Vector2> allAxes = axes; allAxes.insert(allAxes.end(), otherAxes.begin(), otherAxes.end());

	float minOverlapDistance = INFINITY; Vector2 collisionNormal;

	for (Vector2& axis : allAxes) { // For each axis in both shapes
		Range range = getPointProjectionRange(points, axis);
		Range otherRange = getPointProjectionRange(otherPoints, axis);

		bool intersects = (otherRange.min < range.max) && (otherRange.max > range.min);

		// If no intersection on axis, shapes cannot intersect at all
		if (!intersects) { return std::pair<bool, std::pair<Vector2, float>>{ false, { Vector2(),0 }}; }

		float overlapDistance = std::abs(range.min < otherRange.min ? otherRange.min - range.max : range.min - otherRange.max);
		if (overlapDistance < minOverlapDistance) {
			minOverlapDistance = overlapDistance;
			collisionNormal = (direction.dot(axis) < 0) ? -axis : axis;
		}
	}
	return std::pair<bool, std::pair<Vector2, float>> { true, { collisionNormal, minOverlapDistance } }; // All the axes intersected, so the shapes do intersect
}

CollisionInfo CollisionShape::intersects(const CollisionShape& shape, const Vector2& relativeVelocity) {
	// If bounding boxes don't intersect, skip the proper collision code
	if (!getBoundingBox().intersects(shape.getBoundingBox())) { return CollisionInfo(false, Vector2(), 0); }

	bool intersecting = false, willIntersect = false;
	Vector2 collisionNormal; float depth = 0;

	std::pair<bool, std::pair<Vector2, float>> result = getIntersection(getPoints(), shape.getPoints(), getAxes(), shape.getAxes(), getPosition() - shape.getPosition());
	intersecting = result.first; collisionNormal = result.second.first; depth = result.second.second;

	if (relativeVelocity.magnitude() != 0) { // If in motion, project shape by that motion and try again
		// The given velocity is us relative to the other shape, so only we need to be projected
		// This step might not actually be necesary
		std::vector<Vector2> velocityAdjustedPoints = getPoints();	for (Vector2& point : velocityAdjustedPoints) { point += relativeVelocity; }
		std::vector<Vector2> velocityAdjustedAxes = getAxes();		for (Vector2& axis : velocityAdjustedAxes) { axis += relativeVelocity; }

		std::pair<bool,std::pair<Vector2,float>> postVelocityResult = getIntersection(velocityAdjustedPoints, shape.getPoints(),
			velocityAdjustedAxes, shape.getAxes(), getPosition() + relativeVelocity - shape.getPosition());

		bool willIntersect = postVelocityResult.first;
		if (willIntersect) {
			collisionNormal = postVelocityResult.second.first;
			depth = postVelocityResult.second.second;
		}
	}
	return CollisionInfo(intersecting || willIntersect, collisionNormal, depth);
}


void CollisionShape::render(sf::RenderWindow* window) {
	if (renderShape) {
		window->draw(*this);
	}
}

void CollisionShape::enableShapeRender(bool enable) { renderShape = enable; }
void CollisionShape::enableDebugRender(bool enable) { renderDebug = enable; }






RectCollisionShape::RectCollisionShape() : CollisionShape() {}
RectCollisionShape::RectCollisionShape(float left, float top, float width, float height) :
	CollisionShape({ {-left,-top}, {-left + width,-top}, {-left + width,-top + height}, {-left,-top + height} }) {
	setOrigin({-left + width/2,-top + height/2});
}
RectCollisionShape::RectCollisionShape(float width, float height) : RectCollisionShape(0,0,width,height) {}

RectCollisionShape::RectCollisionShape(sf::FloatRect rect) : RectCollisionShape(rect.left,rect.top,rect.width,rect.height) {}

std::vector<Vector2> RectCollisionShape::getAxes() const {
	std::vector<Vector2> axes = CollisionShape::getAxes(); // (The performance gain comes from using the axes, not getting them, so this is fine)
	std::vector<Vector2> importantAxes;
	importantAxes.push_back(axes[0]); // First line (horizontal)
	importantAxes.push_back(axes[1]); // Second line (vertical)
	return importantAxes;			  // All other lines in the rect are parallel to one of these, so irrelevant to the seperating axis theorem
}