#pragma once

#include "Global.h"
#include "Constants.h"

// Interfaces to allow classes to register their instances with ObjectManager


// Hook to update tick. Update will be called every frame as long as object exists.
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

class IRenderedObject {
	int renderLayer;
public:
	IRenderedObject(int renderLayer);
	IRenderedObject();
	~IRenderedObject();

	virtual void render(sf::RenderWindow* window) = 0;

	int getRenderLayer();
	void setRenderLayer(int renderLayer);
};

class IInputListener {
public:
	IInputListener();
	~IInputListener();

	virtual void handleInputEvent(sf::Event* event) = 0;
};

class ICollider {
	CollisionLayer layer;
public:
	ICollider(CollisionLayer layer);
	ICollider();
	~ICollider();

	CollisionLayer getCollisionLayer();

	void setCollisionLayer(CollisionLayer newLayer);
};
