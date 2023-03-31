#include "Manager.h"

Manager::Manager() {
	tickedObjects = std::map<int, GameObject*>();
}


void Manager::registerObject(GameObject* object) {
	tickedObjects.emplace(object->getId(), object);
}
void Manager::deregisterObject(GameObject* object) {
	tickedObjects.erase(object->getId());
}


void Manager::handleInputEvent(sf::Event* event) {
	for (std::pair<const int, GameObject*>& pair : tickedObjects) {
		GameObject* object = pair.second;
		object->handleInputEvent(event);
	}
}
void Manager::process(float deltaTime) {
	for (std::pair<const int, GameObject*>& pair : tickedObjects) {
		GameObject* object = pair.second;
		object->update(deltaTime);
	}
}
void Manager::render(sf::RenderWindow* window) {
	for (std::pair<const int, GameObject*>& pair : tickedObjects) {
		GameObject* object = pair.second;
		object->render(window);
	}
}