#include "Collider.h"

Collider::Collider() { renderDebug = false; }
Collider::Collider(LayerFlags layer, LayerFlags mask) : Collider() {
	replaceCollisionFlags(layer);
	replaceMaskFlags(mask);
}

// -- TODO -- possibly add basic sweep & prune to this if the intersection is too costly with many bodies?
void Collider::update(float delta) {
	thisFrameCollisions.clear();
	for (int i = 0; i < maskFlags.size(); i++) {
		if (maskFlags.test(i)) {
			auto colliders = global::objectManager->getCollidersInLayer((CollisionLayer)i);
			for (ICollider* ptr : colliders) {
				Collider* collider = (Collider*)ptr;
				for (CollisionShape* shape : shapes) { for (CollisionShape* colliderShape : collider->getShapes()) {
					std::pair<bool, Vector2> pair = shape->intersects(*colliderShape);
					if (pair.first) {
						//onCollide(collider, (CollisionLayer)i, pair.second);
						thisFrameCollisions.emplace(collider, pair.second);
					}
				}}
			}
		}
	}
}

/*
void Collider::onCollide(Collider* collider, CollisionLayer layer, Vector2& normal) {
	if (renderDebug) {
		debug::drawText("Colliding with " + layerStrings[(int)layer], getPosition() + Vector2(0, -18), 13, sf::Color::Red);
		debug::drawLine(getPosition(), getPosition() + normal);
	}
}
*/


std::unordered_set<CollisionShape*> Collider::getShapes() const { return shapes; }

std::unordered_map<Collider*, Vector2> Collider::getThisFrameCollisions() const { return thisFrameCollisions; }

bool Collider::isMaskingLayer(CollisionLayer layer) const { return maskFlags.test((int)layer); }

void Collider::setMaskLayer(CollisionLayer layer) { maskFlags.set((int)layer); }
void Collider::clearMaskLayer(CollisionLayer layer) { maskFlags.reset((int)layer); }
void Collider::replaceMaskFlags(LayerFlags newFlags) { maskFlags = newFlags; }

void Collider::addChild(CollisionShape* child) {
	TreeNode::addChild(child);
	shapes.insert(child);
}
void Collider::removeChild(CollisionShape* child) {
	TreeNode::removeChild(child);
	shapes.erase(child);
}

void Collider::enableDebugRender(bool enable, bool full) {
	renderDebug = enable;
	for (CollisionShape* shape : shapes) {
		shape->enableShapeRender(enable);
		shape->enableDebugRender(full);
	}
}