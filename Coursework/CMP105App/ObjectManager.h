#pragma once

#include "Constants.h"
#include "ObjectInterfaces.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <unordered_set>
#include <bitset>

class ITickedObject;
class IRenderedObject;
class IPhysicsObject;
class IInputListener;
class ICollider;

class ObjectManager {

	// Sets of object pointers to be looped through for each type of tick

	std::unordered_set<ITickedObject*> tickedObjects;
	std::unordered_set<IPhysicsObject*> physicsTickedObjects;
	std::unordered_set<IInputListener*> inputListeners;

	// Arrays of sets, giving a seperate set for each layer

	std::unordered_set<IRenderedObject*> renderOrder[MAX_RENDER_LAYER+1];
	std::unordered_set<ICollider*> collisionLayers[MAX_COLLISION_LAYER+1];

public:
	void tickRegisterObject(ITickedObject* object);
	void tickDeregisterObject(ITickedObject* object);

	void physicsRegisterObject(IPhysicsObject* object);
	void physicsDeregisterObject(IPhysicsObject* object);

	void renderRegisterObject(IRenderedObject* object, int renderLayer);
	void renderDeregisterObject(IRenderedObject* object, int renderLayer);

	void registerInputListener(IInputListener* listener);
	void deregisterInputListener(IInputListener* listener);

	void registerCollider(ICollider* collider, CollisionLayer layer);
	void deregisterCollider(ICollider* collider, CollisionLayer layer);
	void registerCollider(ICollider* collider, std::bitset<MAX_COLLISION_LAYER> layerFlags);
	void deregisterCollider(ICollider* collider, std::bitset<MAX_COLLISION_LAYER> layerFlags);


	// Calls handleInputEvent on all ticked objects
	void handleInputEvent(sf::Event* event);

	// Calls update on all ticked objects
	void process(float deltaTime);

	// Calls render on all ticked objects
	void render(sf::RenderWindow* window);


	// Get unordered set of all colliders in given layer
	std::unordered_set<ICollider*> getCollidersInLayer(CollisionLayer layer);
};

