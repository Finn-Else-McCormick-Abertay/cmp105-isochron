#include "ObjectTicker.h"

ObjectTicker::ObjectTicker() {
	tickedObjects = std::map<int, GameObject*>();
}


void ObjectTicker::registerObject(GameObject* object) {
	tickedObjects.emplace(object->getId(), object);
}
void ObjectTicker::unregisterObject(GameObject* object) {
	tickedObjects.erase(object->getId());
}


void ObjectTicker::handleInputEvent(sf::Event* event) {
	for (std::pair<const int, GameObject*>& pair : tickedObjects) {
		GameObject* object = pair.second;
		object->handleInputEvent(event);
	}
}
void ObjectTicker::process(float deltaTime) {
	for (std::pair<const int, GameObject*>& pair : tickedObjects) {
		GameObject* object = pair.second;
		object->update(deltaTime);
	}
}
void ObjectTicker::physicsProcess(float deltaTime) {
	for (std::pair<const int, GameObject*>& pair : tickedObjects) {
		GameObject* object = pair.second;
		object->physicsUpdate(deltaTime);
	}
}
void ObjectTicker::render(sf::RenderWindow* window) {
	for (std::pair<const int, GameObject*>& pair : tickedObjects) {
		GameObject* object = pair.second;
		object->render(window);
	}
}