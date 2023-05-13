#pragma once

#include "Global.h"
#include "Constants.h"

#include <bitset>

// Interfaces to allow classes to register their instances with ObjectManager


// Hook to update tick. update will be called every frame as long as object exists.
class ITickedObject {
public:
	ITickedObject();
	~ITickedObject();

	virtual void update(float delta) = 0;
};

// Hook to physics tick. physicsUpdate will be called every frame as long as object exists.
class IPhysicsObject {
public:
	IPhysicsObject();
	~IPhysicsObject();

	// Update 
	virtual void physicsUpdate(float delta) = 0;
};

// Hook to rendering. Will be rendered every frame
class IRenderedObject {
	int renderLayer;
public:
	IRenderedObject(int renderLayer);
	IRenderedObject();
	~IRenderedObject();

	virtual void render(sf::RenderWindow* window) = 0;

	int getRenderLayer() const;
	void setRenderLayer(int renderLayer);
};

// Hook to input. handleInputEvent will be called for every input event the window recieves
class IInputListener {
public:
	IInputListener();
	~IInputListener();

	virtual void handleInputEvent(sf::Event* event) = 0;
};

// Register as collider to be found by collision checks
class ICollider {
	std::bitset<MAX_COLLISION_LAYER> layerFlags; // Bitset representing layers collider belongs to

public:
	template<typename...CollisionLayer>
	ICollider(CollisionLayer... layer);
	ICollider();
	~ICollider();

	bool isOnCollisionLayer(CollisionLayer layer) const;

	void setCollisionLayer(CollisionLayer layer);
	void clearCollisionLayer(CollisionLayer layer);

	void replaceCollisionFlags(std::bitset<MAX_COLLISION_LAYER> newFlags);
};
