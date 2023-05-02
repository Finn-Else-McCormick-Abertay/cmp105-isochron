#include "TreeNode.h"

TreeNode::TreeNode(TreeNode* parent) {
	this->parent = parent;
}

TreeNode::TreeNode() : TreeNode(NULL) {}

TreeNode::~TreeNode() {
	if (parent != NULL) {
		parent->removeChild(this);
	}
	for (auto& child : children) {
		if (child->parent == this) { child->parent = NULL; }
	}
}


TreeNode* TreeNode::getParent() { return parent; }
std::unordered_set<TreeNode*> TreeNode::getChildren() { return children; }

bool TreeNode::hasChild(TreeNode* child) {
	return children.count(child) != 0;
}

void TreeNode::addChild(TreeNode* child) {
	if (child->parent != NULL) { child->parent->removeChild(child); } // Remove previous parent if any
	child->parent = this;
	children.insert(child);
}

void TreeNode::removeChild(TreeNode* child) {
	if (hasChild(child)) {
		if (child->parent == this) { child->parent = NULL; }
		children.erase(child);
	}
}


bool TreeNode::isObject() { return false; }