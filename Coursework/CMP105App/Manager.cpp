#include "Manager.h"
#include <iostream>

void Manager::registerObject(GameObject* object) {
	tickedObjects.insert(object);
}
void Manager::deregisterObject(GameObject* object) {
	tickedObjects.erase(object);
}


void Manager::handleInputEvent(sf::Event* event) {
	for (GameObject* object : tickedObjects) {
		object->handleInputEvent(event);
	}
}
void Manager::process(float deltaTime) {
	for (GameObject* object : tickedObjects) {
		object->update(deltaTime);
	}
}
void Manager::render(sf::RenderWindow* window) {
	for (GameObject* object : tickedObjects) {
		object->render(window);
	}
}