#include "GameObject.h"

GameObject::GameObject() : ITickedObject() { parent = nullptr; }
GameObject::GameObject(GameObject* parent) : GameObject() {
	if (parent != nullptr) { parent->addChild(this); }
}

GameObject::~GameObject() {
	if (parent != nullptr) { parent->removeChild(this); }
	for (auto& child : children) {
		if (child->parent == this) { child->parent = nullptr; }
	}
}


// Default empty form means derived classes don't have to override if not necesary
void GameObject::update(float delta) {}


GameObject* GameObject::getParent() const { return parent; }
std::unordered_set<GameObject*> GameObject::getChildren() const { return children; }

bool GameObject::hasChild(GameObject* child) const { return children.contains(child); }

void GameObject::addChild(GameObject* child) {
	if (child != nullptr && !hasChild(child)) {
		if (child->parent != nullptr) { child->parent->removeChild(child); } // Remove previous parent if any
		Vector2 childOffset = child->getPosition() - getPosition(); float childRotationOffset = child->getRotation() - getRotation(); // Get child offset relative to us
		child->parent = this;
		children.insert(child);
		child->setPosition(childOffset); child->setRotation(childRotationOffset); // Set offset values (so child remains where it was when pinned)
	}
}

void GameObject::removeChild(GameObject* child) {
	if (child != nullptr && hasChild(child)) {
		if (child->parent == this) { child->parent = nullptr; }
		children.erase(child);
	}
}



void GameObject::pinToParent() {
	if (parent != nullptr) {
		Vector2 parentPosition = parent->getPosition();
		Vector2 rotatedOffset = positionOffset.rotatedBy(parent->getRotation());
		sf::Transformable::setPosition(parentPosition.x + rotatedOffset.x, parentPosition.y + rotatedOffset.y);
		sf::Transformable::setRotation(parent->getRotation() + rotationOffset);
	}
}

void GameObject::repinChildren() {
	for (GameObject* child : children) { child->pinToParent(); }
}

void GameObject::setPosition(float x, float y) {
	if (parent != nullptr) {
		positionOffset.x = x; positionOffset.y = y;
		pinToParent();
	}
	else { sf::Transformable::setPosition(x, y); }
	repinChildren();
}
void GameObject::setPosition(const sf::Vector2f& pos) { setPosition(pos.x, pos.y); }
void GameObject::setRotation(float angle) {
	if (parent != nullptr) {
		rotationOffset = angle;
		pinToParent();
	}
	else { sf::Transformable::setRotation(angle); }
	repinChildren();
}

void GameObject::move(float offsetX, float offsetY) {
	if (parent != nullptr) {
		positionOffset.x += offsetX; positionOffset.y += offsetY;
		pinToParent();
	}
	else { sf::Transformable::move(offsetX, offsetY); }
	repinChildren();
}
void GameObject::move(const sf::Vector2f& offset) { move(offset.x, offset.y); }
void GameObject::rotate(float angle) {
	if (parent != nullptr) {
		rotationOffset += angle;
		pinToParent();
	}
	else { sf::Transformable::rotate(angle); }
	repinChildren();
}