#include "ObjectManager.h"

void ObjectManager::tickRegisterObject(TickedObject* object) {
	tickedObjects.insert(object);
}
void ObjectManager::tickDeregisterObject(TickedObject* object) {
	tickedObjects.erase(object);
}

void ObjectManager::renderRegisterObject(RenderedObject* object, int renderLayer) {
	renderOrder[renderLayer].insert(object);
}

void ObjectManager::renderDeregisterObject(RenderedObject* object, int renderLayer) {
	renderOrder[renderLayer].erase(object);
}



void ObjectManager::handleInputEvent(sf::Event* event) {
	for (TickedObject* object : tickedObjects) {
		object->handleInputEvent(event);
	}
}
void ObjectManager::process(float deltaTime) {
	for (TickedObject* object : tickedObjects) {
		object->update(deltaTime);
	}
}
void ObjectManager::render(sf::RenderWindow* window) {
	window->clear();
	for (auto& map : renderOrder) { for (RenderedObject* object : map) { object->render(window); } }
	window->display();
}