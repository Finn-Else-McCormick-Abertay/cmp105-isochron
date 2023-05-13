#include "ObjectManager.h"

void ObjectManager::tickRegisterObject(ITickedObject* object) { tickedObjects.insert(object); }
void ObjectManager::tickDeregisterObject(ITickedObject* object) { tickedObjects.erase(object); }


void ObjectManager::physicsRegisterObject(IPhysicsObject* object) { physicsTickedObjects.insert(object); }
void ObjectManager::physicsDeregisterObject(IPhysicsObject* object) { physicsTickedObjects.erase(object); }


void ObjectManager::renderRegisterObject(IRenderedObject* object, int renderLayer) {
	if (renderLayer >= 0 && renderLayer <= MAX_RENDER_LAYER) { renderOrder[renderLayer].insert(object); }
}
void ObjectManager::renderDeregisterObject(IRenderedObject* object, int renderLayer) {
	if (renderLayer >= 0 && renderLayer <= MAX_RENDER_LAYER) { renderOrder[renderLayer].erase(object); }
}


void ObjectManager::registerInputListener(IInputListener* listener) { inputListeners.insert(listener); }
void ObjectManager::deregisterInputListener(IInputListener* listener) { inputListeners.erase(listener); }


void ObjectManager::registerCollider(ICollider* collider, CollisionLayer layer) {
	if ((int)layer >= 0 && (int)layer <= MAX_COLLISION_LAYER) { collisionLayers[(int)layer].insert(collider); }
}
void ObjectManager::deregisterCollider(ICollider* collider, CollisionLayer layer) {
	if ((int)layer >= 0 && (int)layer <= MAX_COLLISION_LAYER) { collisionLayers[(int)layer].erase(collider); }
}
void ObjectManager::registerCollider(ICollider* collider, std::bitset<MAX_COLLISION_LAYER> layerFlags) {
	for (int layer = 0; layer < MAX_COLLISION_LAYER; layer++) {
		if (layerFlags[layer]) { collisionLayers[layer].insert(collider); }
	}
}
void ObjectManager::deregisterCollider(ICollider* collider, std::bitset<MAX_COLLISION_LAYER> layerFlags) {
	for (int layer = 0; layer < MAX_COLLISION_LAYER; layer++) {
		if (layerFlags[layer]) { collisionLayers[layer].erase(collider); }
	}
}


void ObjectManager::handleInputEvent(sf::Event* event) {
	for (IInputListener* listener : inputListeners) {
		listener->handleInputEvent(event);
	}
}
void ObjectManager::process(float deltaTime) {
	for (ITickedObject* object : tickedObjects) {
		object->update(deltaTime);
	}
	for (IPhysicsObject* object : physicsTickedObjects) { // This is done in a second step so that all forces for this frame have already been registered
		object->physicsUpdate(deltaTime);
	}
}
void ObjectManager::render(sf::RenderWindow* window) {
	window->clear();
	for (auto& map : renderOrder) { for (IRenderedObject* object : map) { object->render(window); } }
	window->display();
}


std::unordered_set<ICollider*> ObjectManager::getCollidersInLayer(CollisionLayer layer) { return collisionLayers[(int)layer]; }