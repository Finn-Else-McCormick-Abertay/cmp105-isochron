#pragma once

#include "Global.h"
#include "Constants.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "CollisionShape.h"

#include <bitset>
#include <vector>
#include <unordered_set>

#include "Debug.h"

class Collider : public TreeNode, public ITickedObject, public ICollider {
	LayerFlags maskFlags; // Layers collider checks against

	std::unordered_set<CollisionShape*> shapes;

	bool renderDebug;

public:
	Collider(LayerFlags flag, LayerFlags mask);
	Collider();

	void update(float delta);

	virtual void onCollide(Collider* collider, CollisionLayer layer);


	std::unordered_set<CollisionShape*> getShapes() const;

	bool isMaskingLayer(CollisionLayer layer) const;

	void setMaskLayer(CollisionLayer layer);
	void clearMaskLayer(CollisionLayer layer);

	void replaceMaskFlags(LayerFlags newFlags);

	void addChild(CollisionShape* child);
	void removeChild(CollisionShape* child);

	void enableDebugRender(bool enable = true, bool full = false);
};