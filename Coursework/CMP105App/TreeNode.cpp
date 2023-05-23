#include "TreeNode.h"

TreeNode::TreeNode() { parent = nullptr; visible = true; wasVisible = true; }
TreeNode::TreeNode(TreeNode* parent) : TreeNode() { if (parent != nullptr) { parent->addChild(this); } }

TreeNode::~TreeNode() {
	if (parent != nullptr) { parent->removeChild(this); }
	for (auto& child : children) { if (child->parent == this) { child->parent = nullptr; } }
}


TreeNode* TreeNode::getParent() const { return parent; }
std::unordered_set<TreeNode*> TreeNode::getChildren() const { return children; }

bool TreeNode::hasChild(TreeNode* child) const { return children.contains(child); }

void TreeNode::addChild(TreeNode* child) {
	if (child != nullptr && !hasChild(child)) {
		if (child->parent != nullptr) { child->parent->removeChild(child); } // Disconnect child from previous parent if any
		Vector2 childOffset = child->getPosition() - getPosition(); float childRotationOffset = child->getRotation() - getRotation(); // Get child offset relative to us
		child->parent = this; children.insert(child);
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
		// These operations need to ignore the parent stuff cause otherwise it'd be an infinite loop.
		sf::Transformable::setPosition(parent->getPosition() + positionOffset.rotatedBy(parent->getRotation()));
		sf::Transformable::setRotation(parent->getRotation() + rotationOffset);
		repinChildren(); // Pinning continues down tree
	}
}
void TreeNode::repinChildren() { for (TreeNode* child : children) { child->pinToParent(); } }


void TreeNode::setPosition(float x, float y) {
	if (parent != nullptr) { positionOffset.x = x; positionOffset.y = y; pinToParent(); }
	else { sf::Transformable::setPosition(x, y); } repinChildren();
}
void TreeNode::setPosition(const sf::Vector2f& pos) { setPosition(pos.x, pos.y); }

void TreeNode::move(float offsetX, float offsetY) {
	if (parent != nullptr) { positionOffset.x += offsetX; positionOffset.y += offsetY; pinToParent(); }
	else { sf::Transformable::move(offsetX, offsetY); } repinChildren();
}
void TreeNode::move(const sf::Vector2f& offset) { move(offset.x, offset.y); }

void TreeNode::setRotation(float angle) {
	if (parent != nullptr) { rotationOffset = angle; pinToParent(); }
	else { sf::Transformable::setRotation(angle); } repinChildren();
}
void TreeNode::rotate(float angle) {
	if (parent != nullptr) { rotationOffset += angle; pinToParent(); }
	else { sf::Transformable::rotate(angle); } repinChildren();
}




bool TreeNode::isVisible() const { return visible; }
void TreeNode::setVisible(bool newVisible) {
	if (visible == newVisible) { return; }

	if (newVisible == false) { wasVisible = visible; }
	visible = newVisible;
	for (TreeNode* child : children) { child->cascadeVisibility(newVisible); }
}
void TreeNode::show() { setVisible(true); }
void TreeNode::hide() { setVisible(false); }

void TreeNode::cascadeVisibility(bool newVisible) {
	if (newVisible == true) { visible = wasVisible; } else { wasVisible = visible; visible = false; }
	for (TreeNode* child : children) { child->cascadeVisibility(newVisible); }
}