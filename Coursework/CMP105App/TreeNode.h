#pragma once
#include <unordered_set>

class TreeNode {
	TreeNode* parent;
	std::unordered_set<TreeNode*> children;

public:
	TreeNode(TreeNode* parent);
	TreeNode();
	~TreeNode();

	TreeNode* getParent();
	std::unordered_set<TreeNode*> getChildren();
	bool hasChild(TreeNode* child);

	void addChild(TreeNode* child);
	void removeChild(TreeNode* child);

	// If true, transformation functions will be valid on that node.
	virtual bool isObject();

	/* This is a bit of a bodge, I should really come back and refactor this.
		It has to be like this because sprites can't be GameObjects, due
		to both sf::Sprite and GameObject inheriting sf::Transformable. */
};