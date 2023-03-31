#pragma once

#include "Global.h"
#include "ObjectManager.h"

#include <SFML/Graphics.hpp>
#include <vector>

class GameObject : public sf::Transformable {
	GameObject* parent;
	std::vector<GameObject*> children;
public:
	GameObject();
	GameObject(GameObject* parent);
	~GameObject();

	virtual void handleInputEvent(sf::Event* event);
	virtual void update(float delta);
	virtual void render(sf::RenderWindow* window);

	GameObject* getParent();
	std::vector<GameObject*> getChildren();

	void addChild(GameObject* child);
	void removeChild(GameObject* child);
};