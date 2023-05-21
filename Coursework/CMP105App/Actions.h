#pragma once

enum class Action {
	UI_LEFT, UI_RIGHT, UI_UP, UI_DOWN, UI_ENTER, UI_ESCAPE, TABBED_OUT, TABBED_IN,
	RUN_LEFT, RUN_RIGHT, JUMP, SLIDE
};

struct Binding {
	sf::Keyboard::Key key; bool hasKey = false;
	sf::Joystick::Axis controllerAxis; bool hasControllerAxis = false;
	int controllerButton; bool hasControllerButton = false;
	sf::Mouse::Button mouseButton; bool hasMouseButton = false;
	sf::Mouse::Wheel mouseWheel; bool hasMouseWheel = false;
};