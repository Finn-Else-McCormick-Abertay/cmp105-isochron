#pragma once

#include "ObjectInterfaces.h"
#include "Vector2.h"

#include <SFML/Graphics.hpp>

class GameObject : public ITickedObject, public sf::Transformable {
	GameObject* parent;
	std::unordered_set<GameObject*> children;

	Vector2 positionOffset;
	float rotationOffset = 0;

	void pinToParent();
	void repinChildren();

public:
	GameObject(GameObject* parent);
	GameObject();
	~GameObject();

	void update(float delta);

	GameObject* getParent() const;
	std::unordered_set<GameObject*> getChildren() const;
	bool hasChild(GameObject* child) const;

	void addChild(GameObject* child);
	void removeChild(GameObject* child);

	void setPosition(float x, float y);
	void setPosition(const sf::Vector2f& pos);
	void setRotation(float angle);

	void move(float offsetX, float offsetY);
	void move(const sf::Vector2f& offset);
	void rotate(float angle);
};