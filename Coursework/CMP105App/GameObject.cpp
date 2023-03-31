#include "GameObject.h"

GameObject::GameObject() {
	id = Identifier();
	global::manager->registerObject(this);
}

GameObject::GameObject(GameObject* parent) : GameObject() {
	if (parent != NULL) {
		this->parent = parent;
		this->parent->addChild(this);
	}
}

GameObject::~GameObject() {
	if (parent != NULL) { parent->removeChild(this); }
	global::manager->deregisterObject(this);
}

int GameObject::getId() {
	return id.getId();
}

// Default empty forms means children don't have to override them if not necesary
void GameObject::handleInputEvent(sf::Event* event) {}
void GameObject::update(float delta) {}
void GameObject::render(sf::RenderWindow* window) {}

GameObject* GameObject::getParent() { return parent; }
std::vector<GameObject*> GameObject::getChildren() { return children; }

void GameObject::addChild(GameObject* child) {
	children.push_back(child);
}
void GameObject::removeChild(GameObject* child) {
	/* This has to be done with iterators instead of the cleaner
	notation because we are erasing elements as we loop through */
	for (std::vector<GameObject*>::iterator it = children.begin(); it != children.end(); ++it) {
		if (*it == child) { it = children.erase(it); }
	}
}