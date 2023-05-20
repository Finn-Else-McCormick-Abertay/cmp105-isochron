#pragma once

#include "Global.h"
#include "Constants.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "CollisionShape.h"

#include <bitset>
#include <vector>
#include <unordered_set>
#include <unordered_map>

#include "Debug.h"

class Collider : public TreeNode, public ITickedObject, public ICollider {
	LayerFlags maskFlags; // Layers collider checks against

	std::unordered_set<CollisionShape*> shapes; // Shapes can only be convex so you need multiple to represent concave shapes

	std::unordered_map<Collider*,Vector2> thisFrameCollisions;

	bool renderDebug;

public:
	Collider(LayerFlags flag, LayerFlags mask);
	Collider();

	// Test for collisions with all colliders in masked layers
	void update(float delta);

	virtual void onCollide(Collider* collider, CollisionLayer layer, Vector2& normal);

	std::unordered_set<CollisionShape*> getShapes() const;
	std::unordered_map<Collider*, Vector2> getThisFrameCollisions() const;

	bool isMaskingLayer(CollisionLayer layer) const;

	void setMaskLayer(CollisionLayer layer);
	void clearMaskLayer(CollisionLayer layer);

	void replaceMaskFlags(LayerFlags newFlags);

	void addChild(CollisionShape* child); void addChild(TreeNode* child);
	void removeChild(CollisionShape* child); void removeChild(TreeNode* child);

	void enableDebugRender(bool enable = true, bool full = false);
};