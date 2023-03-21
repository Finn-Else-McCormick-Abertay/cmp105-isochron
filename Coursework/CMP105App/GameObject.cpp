#include "GameObject.h"

GameObject::GameObject() {
	id = Identifier();
	global::ticker->registerObject(this);
}

GameObject::~GameObject() {
	global::ticker->unregisterObject(this);
}

int GameObject::getId() {
	return id.getId();
}

// Default empty forms means children don't have to override them if not necesary
void GameObject::handleInputEvent(sf::Event* event) {}
void GameObject::update(float delta) {}
void GameObject::physicsUpdate(float delta) {}
void GameObject::render(sf::RenderWindow* window) {}