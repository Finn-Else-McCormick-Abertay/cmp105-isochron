#pragma once

#include "Global.h"
#include "Constants.h"
#include "Actions.h"

#include <bitset>


// Interfaces to allow classes to register their instances with ObjectManager


// Hook to update tick. update will be called every frame as long as object exists.
class ITickedObject {
	bool isUI;
public:
	ITickedObject(bool isUI = false);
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
	int renderLayer; bool overlay;
public:
	IRenderedObject(int renderLayer, bool overlay = false);
	IRenderedObject();
	~IRenderedObject();

	virtual void render(sf::RenderWindow* window) = 0;

	int getRenderLayer() const;
	void setRenderLayer(int renderLayer);

	bool isOverlay() const;
	void setOverlay(bool isOverlay);
};

// Hook to input. handleRawInputEvent and handleAction will be called for every input event the window recieves
class IInputListener {
public:
	IInputListener();
	~IInputListener();

	virtual void handleRawInputEvent(sf::Event* event);
	virtual void handleAction(Action action, bool isHeld, float actionDelta = 0);
};

// Register as collider to be found by collision checks
class ICollider {
	LayerFlags layerFlags; // Bitset representing layers collider belongs to

public:
	template<typename...CollisionLayer>
	ICollider(CollisionLayer... layer);
	ICollider();
	~ICollider();

	bool isOnCollisionLayer(CollisionLayer layer) const;

	void setCollisionLayer(CollisionLayer layer);
	void clearCollisionLayer(CollisionLayer layer);

	void replaceCollisionFlags(LayerFlags newFlags);
};
