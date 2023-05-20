#include "Collider.h"

Collider::Collider() { renderDebug = false; }
Collider::Collider(LayerFlags layer, LayerFlags mask) : Collider() {
	replaceCollisionFlags(layer);
	replaceMaskFlags(mask);
}

// -- TODO -- possibly add basic sweep & prune to this if the intersection gets too costly with many bodies?
void Collider::update(float delta) {
	thisFrameCollisions.clear();
	for (int i = 0; i < maskFlags.size(); i++) {
		if (maskFlags.test(i)) { // If masking layer
			for (ICollider* ptr : global::objectManager->getCollidersInLayer((CollisionLayer)i)) { // For each collider in layer
				Collider* collider = (Collider*)ptr;
				if (collider == this) { continue; } // Don't collide with self, obviously

				for (CollisionShape* shape : shapes) { for (CollisionShape* colliderShape : collider->getShapes()) { // For each shape in self and collider
					std::pair<bool, Vector2> pair = shape->intersects(*colliderShape);
					bool collided = pair.first; Vector2 normal = pair.second;
					if (collided) {
						thisFrameCollisions.emplace(collider, normal);
						onCollide(collider, (CollisionLayer)i, normal);
					}
				}}
			}
		}
	}
}

void Collider::onCollide(Collider* collider, CollisionLayer layer, Vector2& normal) {
	if (renderDebug) {
		//debug::drawText("Colliding with " + layerStrings[(int)layer], getPosition() + Vector2(0, -18), 10, sf::Color::Red);
		//debug::drawLine(getPosition(), getPosition() + normal);
	}
}


std::unordered_set<CollisionShape*> Collider::getShapes() const { return shapes; }

std::unordered_map<Collider*, Vector2> Collider::getThisFrameCollisions() const { return thisFrameCollisions; }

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