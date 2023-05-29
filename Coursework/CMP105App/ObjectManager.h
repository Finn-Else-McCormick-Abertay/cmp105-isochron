#pragma once

#include "Global.h"

#include "Constants.h"
#include "Actions.h"
#include "ObjectInterfaces.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Audio/Sound.hpp>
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
	sf::Color backgroundColour = sf::Color(200,191,199,255);

	// Sets of object pointers to be looped through for each type of tick

	std::unordered_set<ITickedObject*> tickedObjects;
	std::unordered_set<ITickedObject*> uiTickedObjects;
	std::unordered_set<IPhysicsObject*> physicsTickedObjects;
	std::unordered_set<IInputListener*> inputListeners;

	// Arrays of sets, giving a seperate set for each layer

	std::unordered_set<IRenderedObject*> renderOrder[MAX_RENDER_LAYER+1];
	std::unordered_set<IRenderedObject*> overlayRenderOrder[MAX_RENDER_LAYER+1];
	std::unordered_set<ICollider*> collisionLayers[MAX_COLLISION_LAYER+1];

	// Objects to be rendered at the end of the frame, for debug purposes

	std::unordered_map<sf::Drawable*,int> debugRenderQueue;

	sf::View* activeView; sf::View* overlayView;

public:
	void tickRegisterObject(ITickedObject* object);
	void tickDeregisterObject(ITickedObject* object);

	void uiRegisterObject(ITickedObject* object);
	void uiDeregisterObject(ITickedObject* object);

	void physicsRegisterObject(IPhysicsObject* object);
	void physicsDeregisterObject(IPhysicsObject* object);

	void renderRegisterObject(IRenderedObject* object, int renderLayer);
	void renderDeregisterObject(IRenderedObject* object, int renderLayer);

	void overlayRenderRegisterObject(IRenderedObject* object, int renderLayer);
	void overlayRenderDeregisterObject(IRenderedObject* object, int renderLayer);

	void registerInputListener(IInputListener* listener);
	void deregisterInputListener(IInputListener* listener);

	void registerCollider(ICollider* collider, CollisionLayer layer);
	void deregisterCollider(ICollider* collider, CollisionLayer layer);
	void registerCollider(ICollider* collider, LayerFlags layerFlags);
	void deregisterCollider(ICollider* collider, LayerFlags layerFlags);


	// Calls handleRawInputEvent on all input listeners
	void handleRawInputEvent(sf::Event* event);
	// Calls handleAction on all input listeners
	void handleAction(Action action, bool isHeld, float actionDelta = 0);

	// Calls update on all ticked objects
	void process(float deltaTime);
	// Calls update on all UI ticked objects
	void uiProcess(float deltaTime);
	// Calls physicsUpdate on all physics ticked objects
	void physicsProcess(float deltaTime);

	// Calls render on all ticked objects
	void render();


	// Get unordered set of all colliders in given layer
	std::unordered_set<ICollider*> getCollidersInLayer(CollisionLayer layer);

	// Add a debug object to be drawn after render for specified number of frames
	// The drawable will be deleted when it stops rendering, so only pass in objects on heap 
	void addDebugDraw(sf::Drawable*, unsigned int frames = 1);

	sf::RenderWindow& getWindow();
	void setWindow(sf::RenderWindow*);

	sf::View& getActiveView();
	sf::View& getOverlayView();

	void setActiveView(sf::View* = nullptr);
	void setOverlayView(sf::View* = nullptr);
};

