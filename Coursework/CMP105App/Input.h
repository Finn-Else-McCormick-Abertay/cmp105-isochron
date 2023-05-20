#pragma once

#include "Global.h"

#include "ObjectManager.h"
#include "GameState.h"

#include <SFML/Graphics.hpp>
#include <set>
#include <unordered_map>

#include "Actions.h"

class ObjectManager;
class GameState;

class Input {
	int activeJoystick = -1;

	std::unordered_map<sf::Keyboard::Key, Action> keyBindings;
	std::unordered_map<sf::Joystick::Axis, Action> controllerAxisBindings;
	std::unordered_map<int, Action> controllerButtonBindings;
	std::unordered_map<sf::Mouse::Button, Action> mouseButtonBindings;
	std::unordered_map<sf::Mouse::Wheel, Action> mouseWheelBindings;

	std::unordered_map<Action, Binding> mapping;

	std::set<sf::Keyboard::Key> heldKeys;
	std::set<sf::Mouse::Button> heldMouseButtons;
	std::set<int> heldControllerButtons;

public:
	Input();

	void update(sf::RenderWindow* window);

	void bind(sf::Keyboard::Key bind, Action action);
	void bind(sf::Joystick::Axis bind, Action action);
	void bind(int bind, Action action);
	void bind(sf::Mouse::Button bind, Action action);
	void bind(sf::Mouse::Wheel bind, Action action);

	void unbind(sf::Keyboard::Key bind);
	void unbind(sf::Joystick::Axis bind);
	void unbind(int bind);
	void unbind(sf::Mouse::Button bind);
	void unbind(sf::Mouse::Wheel bind);
};