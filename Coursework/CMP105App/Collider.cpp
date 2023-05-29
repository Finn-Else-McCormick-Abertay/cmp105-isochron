#include "Collider.h"

Collider::Collider() { renderDebug = false; }
Collider::Collider(LayerFlags layer, LayerFlags mask) : Collider() {
	replaceCollisionFlags(layer);
	replaceMaskFlags(mask);
}

void Collider::update(float delta) {
	Vector2 velocity = getVelocity();

	for (int i = 0; i < maskFlags.size(); i++) {
		if (maskFlags.test(i)) { // If masking layer
			for (ICollider* ptr : global::objectManager->getCollidersInLayer((CollisionLayer)i)) { // For each collider in layer
				Collider* collider = (Collider*)ptr;
				Vector2 otherVelocity = collider->getVelocity();
				if (collider == this) { continue; } // Don't collide with self, obviously

				for (CollisionShape* shape : shapes) { for (CollisionShape* otherShape : collider->getShapes()) { // For each shape in self and collider
					CollisionInfo collision = shape->intersects(*otherShape, otherVelocity - velocity);
					if (collision.hasCollided) {
						/*CollisionShape::SignificantEdgeInfo significantEdge = shape->getSignificantEdge(-collision.normal),
													otherSignificantEdge = otherShape->getSignificantEdge(collision.normal);
						std::vector<Vector2> collisionPoints = calculateCollisionPoints(significantEdge, otherSignificantEdge);
						collision.points = collisionPoints;*/
						collision.layer = (CollisionLayer)i;
						onCollide(collider, collision);
					}
				}}
			}
		}
	}
}

/*
std::vector<Vector2> Collider::calculateCollisionPoints(CollisionShape::SignificantEdgeInfo& info, CollisionShape::SignificantEdgeInfo& otherInfo) const {
	CollisionShape::SignificantEdgeInfo* incidentInfo; CollisionShape::SignificantEdgeInfo* referenceInfo;
	if (info.absoluteDifference < otherInfo.absoluteDifference) { incidentInfo = &info; referenceInfo = &otherInfo; }
	else { incidentInfo = &otherInfo; referenceInfo = &info; }

	auto distanceBetween = [](Vector2 point, std::pair<Vector2, Vector2> edge) {
		return Vector2::dot(point - edge.first, Vector2(edge.first.y - edge.second.y, edge.second.x - edge.first.x));
	};

	auto overlap = [](std::pair<Vector2, Vector2> a, std::pair<Vector2, Vector2> b) {
		float x1 = a.first.x, y1 = a.first.y, x2 = a.second.x, y2 = a.second.y;
		float x3 = b.first.x, y3 = b.first.y, x4 = b.second.x, y4 = b.second.y;

		float denominator = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

		if (denominator == 0) { return std::make_pair(Vector2(), false); } // If edges are parallel (head-on collision)

		Vector2 intersectionPoint;

		float t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denominator;
		float u = ((x1 - x3) * (y1 - y2) - (y1 - y3) * (x1 - x1)) / denominator;

		if (t >= 0 && t <= 1) { intersectionPoint = { x1 + t * (x2 - x1), y1 + t * (y2 - y1) }; }
		else if (u >= 0 && u <= 1) { intersectionPoint = { x3 + u * (x4 - x3), y3 + u * (y4 - y3) }; }

		return std::make_pair(intersectionPoint, true);
	};

	std::pair<Vector2, Vector2> clippedIncident = incidentInfo->edge;
	std::pair<float, float> incidentDistances = { 0,0 };

	for (std::pair<Vector2, Vector2>& edge : referenceInfo->adjacentEdges) {
		if (distanceBetween(incidentInfo->edge.first, {edge.second,edge.first}) > 0) {
			auto pair = overlap(clippedIncident, edge);
			if (pair.second) {
				clippedIncident.first = pair.first;
				incidentDistances.first = distanceBetween(incidentInfo->edge.first, { edge.second,edge.first });
			}
		}
		if (distanceBetween(incidentInfo->edge.second, {edge.second,edge.first}) > 0) {
			auto pair = overlap(clippedIncident, edge);
			if (pair.second) {
				clippedIncident.second = pair.first;
				incidentDistances.second = distanceBetween(incidentInfo->edge.second, { edge.second,edge.first });
			}
		}
	}

	std::vector<Vector2> validPoints;
	if (distanceBetween(clippedIncident.first, referenceInfo->edge) < 0) { validPoints.push_back({ clippedIncident.first }); }
	if (distanceBetween(clippedIncident.second, referenceInfo->edge) < 0) { validPoints.push_back({ clippedIncident.second }); }

	return validPoints;
}
*/

void Collider::onCollide(Collider* collider, CollisionInfo& collision) {
	/*if (renderDebug) {
		debug::drawText("Colliding with " + layerStrings[(int)layer], getPosition() + Vector2(0, -18), 10, sf::Color::Red);
		debug::drawLine(getPosition(), getPosition() + collision.normal);
	}*/
}


std::unordered_set<CollisionShape*> Collider::getShapes() const { return shapes; }

Vector2 Collider::getVelocity() const { return Vector2(); }

bool Collider::isMaskingLayer(CollisionLayer layer) const { return maskFlags.test((int)layer); }

void Collider::setMaskLayer(CollisionLayer layer) { maskFlags.set((int)layer); }
void Collider::clearMaskLayer(CollisionLayer layer) { maskFlags.reset((int)layer); }
void Collider::replaceMaskFlags(LayerFlags newFlags) { maskFlags = newFlags; }

void Collider::addChild(CollisionShape* child) { TreeNode::addChild(child); shapes.insert(child); }
void Collider::addChild(TreeNode* child) { TreeNode::addChild(child); }
void Collider::removeChild(CollisionShape* child) { TreeNode::removeChild(child); shapes.erase(child); }
void Collider::removeChild(TreeNode* child) { TreeNode::removeChild(child); }

void Collider::enableDebugRender(bool enable, bool full) {
	renderDebug = enable;
	for (CollisionShape* shape : shapes) {
		shape->enableShapeRender(enable);
		shape->enableDebugRender(full);
	}
}