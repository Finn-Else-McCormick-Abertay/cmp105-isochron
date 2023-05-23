#pragma once

#include "Vector2.h"
#include <unordered_set>

#include <SFML/Graphics.hpp>

#include "Debug.h"

class TreeNode : public sf::Transformable {
	bool visible; bool wasVisible;
	
protected:
	TreeNode* parent;
	std::unordered_set<TreeNode*> children;

	Vector2 positionOffset;
	float rotationOffset = 0;

	// Set position relative to parent's position
	void pinToParent();
	// Call pinToParent on all children
	virtual void repinChildren();

	void cascadeVisibility(bool);

public:
	TreeNode(TreeNode* parent);
	TreeNode();
	~TreeNode();

	TreeNode* getParent() const;
	std::unordered_set<TreeNode*> getChildren() const;
	bool hasChild(TreeNode* child) const;

	void addChild(TreeNode* child);
	void removeChild(TreeNode* child);

	void setPosition(float x, float y);
	void setPosition(const sf::Vector2f& pos);
	void move(float offsetX, float offsetY);
	void move(const sf::Vector2f& offset);

	void setRotation(float angle);
	void rotate(float angle);

	bool isVisible() const;
	virtual void setVisible(bool);
	void show(); void hide();
};