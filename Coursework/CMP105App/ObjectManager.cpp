#include "ObjectManager.h"

void ObjectManager::registerObject(GameObject* object) {
	tickedObjects.insert(object);
}
void ObjectManager::deregisterObject(GameObject* object) {
	tickedObjects.erase(object);
}


void ObjectManager::handleInputEvent(sf::Event* event) {
	for (GameObject* object : tickedObjects) {
		object->handleInputEvent(event);
	}
}
void ObjectManager::process(float deltaTime) {
	for (GameObject* object : tickedObjects) {
		object->update(deltaTime);
	}
}
void ObjectManager::render(sf::RenderWindow* window) {
	window->clear();
	for (GameObject* object : tickedObjects) {
		object->render(window);
	}
	window->display();
}