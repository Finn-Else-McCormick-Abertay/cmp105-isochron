#pragma once

#include "Constants.h"
#include "GameObject.h"

#include <bitset>

class Collider : public GameObject, public ICollider {

	std::bitset<MAX_COLLISION_LAYER> maskFlags; // Layers collider checks against

public:
	void update(float delta);

	//virtual void onCollide(Collider* collider) = 0;
};