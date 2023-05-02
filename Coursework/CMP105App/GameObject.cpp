#include "GameObject.h"

GameObject::GameObject(TreeNode* parent) : TreeNode(parent), ITickedObject() {}
GameObject::GameObject() : GameObject(NULL) {}

// Default empty form means derived classes don't have to override if not necesary
void GameObject::update(float delta) {}

void GameObject::moveToParentPosition() {
	TreeNode* parent = getParent();
	if (parent != NULL && parent->isObject()) {						// if has parent which is object (and therefore has a position)
		setPosition(((sf::Transformable*)parent)->getPosition());	// set own position to parent's position
	}
}

bool GameObject::isObject() { return true; }