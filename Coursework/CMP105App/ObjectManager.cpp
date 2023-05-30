#include "ObjectManager.h"

void ObjectManager::tickRegisterObject(ITickedObject* object) { tickedObjects.insert(object); }
void ObjectManager::tickDeregisterObject(ITickedObject* object) { tickedObjects.erase(object); }


void ObjectManager::uiRegisterObject(ITickedObject* object) { uiTickedObjects.insert(object); }
void ObjectManager::uiDeregisterObject(ITickedObject* object) { uiTickedObjects.erase(object); }


void ObjectManager::physicsRegisterObject(IPhysicsObject* object) { physicsTickedObjects.insert(object); }
void ObjectManager::physicsDeregisterObject(IPhysicsObject* object) { physicsTickedObjects.erase(object); }


void ObjectManager::renderRegisterObject(IRenderedObject* object, int renderLayer) { renderOrder[renderLayer].insert(object); }
void ObjectManager::renderDeregisterObject(IRenderedObject* object, int renderLayer) { renderOrder[renderLayer].erase(object); }


void ObjectManager::overlayRenderRegisterObject(IRenderedObject* object, int renderLayer) { overlayRenderOrder[renderLayer].insert(object); }
void ObjectManager::overlayRenderDeregisterObject(IRenderedObject* object, int renderLayer) { overlayRenderOrder[renderLayer].erase(object); }


void ObjectManager::registerInputListener(IInputListener* listener) { inputListeners.insert(listener); }
void ObjectManager::deregisterInputListener(IInputListener* listener) { inputListeners.erase(listener); }


void ObjectManager::registerCollider(ICollider* collider, CollisionLayer layer) {
	if ((int)layer >= 0 && (int)layer <= MAX_COLLISION_LAYER) { collisionLayers[(int)layer].insert(collider); }
}
void ObjectManager::deregisterCollider(ICollider* collider, CollisionLayer layer) {
	if ((int)layer >= 0 && (int)layer <= MAX_COLLISION_LAYER) { collisionLayers[(int)layer].erase(collider); }
}
void ObjectManager::registerCollider(ICollider* collider, LayerFlags layerFlags) {
	for (int layer = 0; layer < MAX_COLLISION_LAYER; layer++) {
		if (layerFlags[layer]) { collisionLayers[layer].insert(collider); }
	}
}
void ObjectManager::deregisterCollider(ICollider* collider, LayerFlags layerFlags) {
	for (int layer = 0; layer < MAX_COLLISION_LAYER; layer++) {
		if (layerFlags[layer]) { collisionLayers[layer].erase(collider); }
	}
}

void ObjectManager::handleRawInputEvent(sf::Event* event) { for (IInputListener* listener : inputListeners) { listener->handleRawInputEvent(event); } }
void ObjectManager::handleAction(Action action, bool isHeld, float actionDelta) { for (IInputListener* listener : inputListeners) { listener->handleAction(action,isHeld,actionDelta); } }

void ObjectManager::process(float deltaTime) { for (ITickedObject* object : tickedObjects) { object->update(deltaTime); } }

void ObjectManager::uiProcess(float deltaTime) { for (ITickedObject* object : uiTickedObjects) { object->update(deltaTime); } }

// This is done in a second step so that all forces for this frame have already been set
void ObjectManager::physicsProcess(float deltaTime) { for (IPhysicsObject* object : physicsTickedObjects) { object->physicsUpdate(deltaTime); } }

void ObjectManager::render() {
	window->clear(backgroundColour);
	// Render scene
	if (activeView != nullptr) {
		window->setView(*activeView);
		for (auto& map : renderOrder) { for (IRenderedObject* object : map) { object->render(window); } }
	}

	// Render debug elements
	for (auto it = debugRenderQueue.cbegin(), next_it = it; it != debugRenderQueue.cend(); it = next_it) {
		++next_it; // This loop structure lets us delete from the set while looping through it
		sf::Drawable* drawable = it->first; window->draw(*drawable); debugRenderQueue[drawable]--;
		if (debugRenderQueue[drawable] <= 0) { debugRenderQueue.erase(drawable); delete drawable; }
	}

	if (overlayView != nullptr) {
		// Render UI on top
		window->setView(*overlayView);
		for (auto& map : overlayRenderOrder) { for (IRenderedObject* object : map) { object->render(window); } }
	}
	window->display();
}


std::unordered_set<ICollider*> ObjectManager::getCollidersInLayer(CollisionLayer layer) { return collisionLayers[(int)layer]; }

void ObjectManager::addDebugDraw(sf::Drawable* drawable, unsigned int frames) { debugRenderQueue.insert_or_assign(drawable, frames); }

sf::RenderWindow& ObjectManager::getWindow() { return *window; }
void ObjectManager::setWindow(sf::RenderWindow* newWindow) { window = newWindow; }

sf::View& ObjectManager::getActiveView() { return *activeView; }
sf::View& ObjectManager::getOverlayView() { return *overlayView; }

void ObjectManager::setActiveView(sf::View* view) { if (view != nullptr) { activeView = view; } }
void ObjectManager::setOverlayView(sf::View* view) { if (view != nullptr) { overlayView = view; } }