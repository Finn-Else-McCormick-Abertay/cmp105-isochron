#pragma once

#include "Global.h"

#include <SFML/Graphics.hpp>
#include <map>
#include "Vector2.h"
#include "ObjectManager.h"

class ObjectManager;

class Input {
public:
	Input();

	enum class Action { LEFT, RIGHT, UP, DOWN, SELECT, JUMP };

private:
	enum class ButtonState { NOT_PRESSED, HELD, JUST_PRESSED, JUST_RELEASED, NULL_STATE };

	struct Mouse {
		int x, y; int lastX, lastY;
		ButtonState left, middle, right;
	} mouse;

	ButtonState keys[256]{ ButtonState::NOT_PRESSED };

	// This is set up this way to allow for control rebinding
	struct LogicalAction {
		sf::Keyboard::Key key; bool usesKey = false;
		sf::Mouse::Button mouseButton; bool usesMouseButton = false;
	};

	std::map<Action, LogicalAction> actionMap;

	void setAction(Action action, sf::Keyboard::Key key);
	void setAction(Action action, sf::Mouse::Button mouseButton);

	void setKeyState(sf::Keyboard::Key key, bool state);
	void setMouseState(sf::Mouse::Button, bool state);

	void setMousePosition(int x, int y);

	ButtonState getActionState(Action action);

public:
	void update(sf::RenderWindow* window);

	Vector2 getMousePos();

	bool isActionJustPressed(Action action);
	bool isActionJustReleased(Action action);
	bool isActionDown(Action action);
};