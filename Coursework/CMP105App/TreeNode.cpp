#include "TreeNode.h"

TreeNode::TreeNode() { parent = nullptr; }
TreeNode::TreeNode(TreeNode* parent) : TreeNode() {
	if (parent != nullptr) { parent->addChild(this); }
}

TreeNode::~TreeNode() {
	if (parent != nullptr) { parent->removeChild(this); }
	for (auto& child : children) {
		if (child->parent == this) { child->parent = nullptr; }
	}
}



TreeNode* TreeNode::getParent() const { return parent; }
std::unordered_set<TreeNode*> TreeNode::getChildren() const { return children; }

bool TreeNode::hasChild(TreeNode* child) const { return children.contains(child); }

void TreeNode::addChild(TreeNode* child) {
	if (child != nullptr && !hasChild(child)) {
		if (child->parent != nullptr) { child->parent->removeChild(child); } // Remove previous parent if any
		Vector2 childOffset = child->getPosition() - getPosition(); float childRotationOffset = child->getRotation() - getRotation(); // Get child offset relative to us
		child->parent = this;
		children.insert(child);
		child->setPosition(childOffset); child->setRotation(childRotationOffset); // Set offset values (so child remains where it was when pinned)
	}
}

void TreeNode::removeChild(TreeNode* child) {
	if (child != nullptr && hasChild(child)) {
		if (child->parent == this) { child->parent = nullptr; }
		children.erase(child);
	}
}



void TreeNode::pinToParent() {
	if (parent != nullptr) {
		Vector2 parentPosition = parent->getPosition();
		Vector2 rotatedOffset = positionOffset.rotatedBy(parent->getRotation());
		sf::Transformable::setPosition(parentPosition.x + rotatedOffset.x, parentPosition.y + rotatedOffset.y);
		sf::Transformable::setRotation(parent->getRotation() + rotationOffset);
		repinChildren(); // Continues down the tree
	}
}

void TreeNode::repinChildren() { for (TreeNode* child : children) { child->pinToParent(); } }

void TreeNode::setPosition(float x, float y) {
	if (parent != nullptr) {
		positionOffset.x = x; positionOffset.y = y;
		pinToParent();
	}
	else { sf::Transformable::setPosition(x, y); }
	repinChildren();
}
void TreeNode::setPosition(const sf::Vector2f& pos) { setPosition(pos.x, pos.y); }
void TreeNode::setRotation(float angle) {
	if (parent != nullptr) {
		rotationOffset = angle;
		pinToParent();
	}
	else { sf::Transformable::setRotation(angle); }
	repinChildren();
}

void TreeNode::move(float offsetX, float offsetY) {
	if (parent != nullptr) {
		positionOffset.x += offsetX; positionOffset.y += offsetY;
		pinToParent();
	}
	else { sf::Transformable::move(offsetX, offsetY); }
	repinChildren();
}
void TreeNode::move(const sf::Vector2f& offset) { move(offset.x, offset.y); }
void TreeNode::rotate(float angle) {
	if (parent != nullptr) {
		rotationOffset += angle;
		pinToParent();
	}
	else { sf::Transformable::rotate(angle); }
	repinChildren();
}