#pragma once

#include "Constants.h"
#include "ObjectInterfaces.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <unordered_set>
#include <unordered_map>
#include <bitset>
#include <functional>

#include "Debug.h"

class ITickedObject;
class IRenderedObject;
class IPhysicsObject;
class IInputListener;
class ICollider;

class ObjectManager {
	sf::RenderWindow* window;

	// Sets of object pointers to be looped through for each type of tick

	std::unordered_set<ITickedObject*> tickedObjects;
	std::unordered_set<IPhysicsObject*> physicsTickedObjects;
	std::unordered_set<IInputListener*> inputListeners;

	// Arrays of sets, giving a seperate set for each layer

	std::unordered_set<IRenderedObject*> renderOrder[MAX_RENDER_LAYER+1];
	std::unordered_set<ICollider*> collisionLayers[MAX_COLLISION_LAYER+1];

	// Objects to be rendered at the end of the frame, for debug purposes

	std::unordered_map<sf::Drawable*,int> debugRenderQueue;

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
	void registerCollider(ICollider* collider, LayerFlags layerFlags);
	void deregisterCollider(ICollider* collider, LayerFlags layerFlags);


	// Calls handleInputEvent on all ticked objects
	void handleInputEvent(sf::Event* event);

	// Calls update on all ticked objects
	void process(float deltaTime);

	// Calls render on all ticked objects
	void render();


	// Get unordered set of all colliders in given layer
	std::unordered_set<ICollider*> getCollidersInLayer(CollisionLayer layer);

	// Add a debug object to be drawn after render for specified number of frames
	// The drawable will be deleted when it stops rendering, so only pass in objects on heap 
	void addDebugDraw(sf::Drawable*, unsigned int frames = 1);

	void setWindow(sf::RenderWindow*);

	void setActiveCamera(sf::View* = nullptr);
};

