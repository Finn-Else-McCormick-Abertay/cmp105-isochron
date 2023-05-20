#include "CollisionShape.h"

CollisionShape::CollisionShape() { color = sf::Color::Black; renderShape = false; renderDebug = false; }
CollisionShape::CollisionShape(std::vector<Vector2> points) : CollisionShape() {
	this->points = points;
	vertices.resize(points.size()); vertices.setPrimitiveType(sf::LineStrip);
	for (Vector2& point : points) { vertices.append(point); } vertices.append(points[0]);
}

void CollisionShape::draw(sf::RenderTarget& target, sf::RenderStates states) const {
	states.transform = getTransform();
	target.draw(vertices, states);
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
	for (Vector2& edge : edges) { normals.push_back(Vector2(edge.y, -edge.x)); }
	return normals;
}
std::vector<Vector2> CollisionShape::getAxes() const { return getNormals(); }

std::pair<bool, Vector2> CollisionShape::intersects(const CollisionShape& shape) {
	std::vector<Vector2> points[2] = { getPoints(), shape.getPoints() };
	std::vector<Vector2> axes[2] = { getAxes(), shape.getAxes() };

	float minOverlapDistance = INFINITY; Vector2 collisionNormal;

	for (int i = 0; i < 2; i++) {
		int axisNum = 0;
		for (Vector2& axis : axes[i]) {
			if (renderDebug) {
				sf::Color axisColour = (i == 0 ? sf::Color(255, 0, 0, 50) : sf::Color(0, 0, 255, 50));
				Vector2 offsetVector = axis.normalised() * 15.0f;
				Vector2 originPoint = (i == 0 ? getPosition() : shape.getPosition());
				debug::drawLine(originPoint + offsetVector, originPoint + offsetVector + axis, 10, axisColour);
				debug::drawText(to_string(axisNum),originPoint + offsetVector + axis, 15, axisColour);
			}
			float min[2] = {INFINITY, INFINITY}; float max[2] = {-INFINITY, -INFINITY};
			for (int j = 0; j < 2; j++) {
				for (Vector2& point : points[j]) {
					Vector2 projection = axis * (float)((point.x * axis.x + point.y * axis.y) / (pow(axis.x, 2) + pow(axis.y, 2))); // Project point onto axis

					float dotProduct = projection.dot(axis); // Get position of point along axis as scalar value
					min[j] = std::min(min[j], dotProduct); // Get furthest left point on the line (for given shape)
					max[j] = std::max(max[j], dotProduct); // Get furthest right point on the line (for given shape)

					if (renderDebug) {
						sf::Color pointColour = (j == 0 ? sf::Color(255, 0, 0, 50) : sf::Color(0, 0, 255, 50));
						debug::drawPoint(point, 10, pointColour);
						if (projection.x < 0) { projection.x += 1920/2.0; }
						debug::drawPoint(projection, 5, pointColour);
						Vector2 productOffset;
						if (dotProduct < 0) { productOffset.x = 70; }
						debug::drawText(to_string((int)dotProduct, "|", i, ",", j), projection + productOffset, 15, pointColour);
					}
				}
			}
			if (!(min[1] < max[0] && max[1] > min[0])) { // If projected ranges do not intersect
				if (renderDebug) { debug::drawText(to_string("Failed at axis ", axisNum), getPosition()); }
				return std::make_pair(false,Vector2()); // Then the shapes cannot intersect
			}

			float overlapDistance = std::abs(min[0] < min[1] ? min[1] - max[0] : min[0] - max[1]);
			if (overlapDistance < minOverlapDistance) {
				minOverlapDistance = overlapDistance;
				Vector2 direction = getPosition() - shape.getPosition();
				collisionNormal = (direction.dot(axis) < 0) ? -axis : axis;
			}
			axisNum++;
		}
	}
	return std::make_pair(true, collisionNormal); // All the axes intersected, so the shapes do intersect
}

void CollisionShape::render(sf::RenderWindow* window) {
	if (renderShape) {
		for (int i = 0; i < vertices.getVertexCount(); i++) { vertices[i].color = color; }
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