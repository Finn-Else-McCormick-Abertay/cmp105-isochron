#pragma once

#include "Constants.h"
#include "GameObject.h"

#include <set>

class Collider : public GameObject, public ICollider {

	std::set<CollisionLayer> layer; // Layers collider belongs to

	std::set<CollisionLayer> mask; // Layers collider checks against

};