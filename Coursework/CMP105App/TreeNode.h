#pragma once

#include "Vector2.h"
#include <unordered_set>

#include <SFML/Graphics.hpp>

#include "Debug.h"

class TreeNode : public sf::Transformable {
	TreeNode* parent;
	std::unordered_set<TreeNode*> children;

	Vector2 positionOffset;
	float rotationOffset = 0;

	void pinToParent();
	void repinChildren();

public:
	TreeNode(TreeNode* parent);
	TreeNode();
	~TreeNode();

	TreeNode* getParent() const;
	std::unordered_set<TreeNode*> getChildren() const;
	bool hasChild(TreeNode* child) const;

	virtual void addChild(TreeNode* child);
	virtual void removeChild(TreeNode* child);

	void setPosition(float x, float y);
	void setPosition(const sf::Vector2f& pos);
	void setRotation(float angle);

	void move(float offsetX, float offsetY);
	void move(const sf::Vector2f& offset);
	void rotate(float angle);
};