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

	virtual bool isObject();
};