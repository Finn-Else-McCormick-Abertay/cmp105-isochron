#pragma once

#include "Global.h"
#include "Identifier.h"
#include "Manager.h"

#include <SFML/Graphics.hpp>
#include <vector>

class GameObject : public sf::Transformable {
	Identifier id;

	GameObject* parent;
	std::vector<GameObject*> children;
public:
	GameObject();
	GameObject(GameObject* parent);
	~GameObject();

	virtual void handleInputEvent(sf::Event* event);
	virtual void update(float delta);
	virtual void render(sf::RenderWindow* window);

	int getId();

	GameObject* getParent();
	std::vector<GameObject*> getChildren();

	void addChild(GameObject* child);
	void removeChild(GameObject* child);
};