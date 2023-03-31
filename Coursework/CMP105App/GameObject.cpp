#include "GameObject.h"

GameObject::GameObject() {
	id = Identifier();
	global::manager->registerObject(this);
}

GameObject::~GameObject() {
	global::manager->deregisterObject(this);
}

int GameObject::getId() {
	return id.getId();
}

// Default empty forms means children don't have to override them if not necesary
void GameObject::handleInputEvent(sf::Event* event) {}
void GameObject::update(float delta) {}
void GameObject::render(sf::RenderWindow* window) {}