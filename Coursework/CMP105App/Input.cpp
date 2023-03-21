#include "Input.h"


Input::Input() {
	setAction(Action::LEFT,sf::Keyboard::A);
	setAction(Action::RIGHT, sf::Keyboard::D);
	setAction(Action::UP, sf::Keyboard::W);
	setAction(Action::DOWN, sf::Keyboard::S);
	setAction(Action::JUMP, sf::Keyboard::Space);
	setAction(Action::SELECT, sf::Keyboard::Enter);
}

void Input::update(sf::RenderWindow* window, ObjectTicker* ticker)
{
	sf::Event event;
	while (window->pollEvent(event))
	{
		switch (event.type) {
		case sf::Event::Closed:
			window->close(); break;
		case sf::Event::Resized:
			window->setView(sf::View(sf::FloatRect(0.f, 0.f, (float)event.size.width, (float)event.size.height))); break;
		case sf::Event::KeyPressed:
			setKeyState(event.key.code, true); break;
		case sf::Event::KeyReleased:
			setKeyState(event.key.code, false); break;
		case sf::Event::MouseMoved:
			setMousePosition(event.mouseMove.x, event.mouseMove.y); break;
		case sf::Event::MouseButtonPressed:
			setMouseState(event.mouseButton.button, true); break;
		case sf::Event::MouseButtonReleased:
			setMouseState(event.mouseButton.button, false); break;
		}
		ticker->handleInputEvent(&event); // Handle input for all game objects
	}
	// Progress states
	for (ButtonState& key : keys) {
		if (key == ButtonState::JUST_PRESSED) { key = ButtonState::HELD; }
		else if (key == ButtonState::JUST_RELEASED) { key = ButtonState::NOT_PRESSED; }
	}
	if (mouse.left == ButtonState::JUST_PRESSED) { mouse.left = ButtonState::HELD; }
	else if (mouse.left == ButtonState::JUST_RELEASED) { mouse.left = ButtonState::NOT_PRESSED; }
	if (mouse.middle == ButtonState::JUST_PRESSED) { mouse.middle = ButtonState::HELD; }
	else if (mouse.middle == ButtonState::JUST_RELEASED) { mouse.middle = ButtonState::NOT_PRESSED; }
	if (mouse.right == ButtonState::JUST_PRESSED) { mouse.right = ButtonState::HELD; }
	else if (mouse.right == ButtonState::JUST_RELEASED) { mouse.right = ButtonState::NOT_PRESSED; }
}

// SETTERS

void Input::setAction(Action action, sf::Keyboard::Key key) {
	actionMap[action].usesKey = true;
	actionMap[action].key = key;
}

void Input::setAction(Action action, sf::Mouse::Button mouseButton) {
	actionMap[action].usesMouseButton = true;
	actionMap[action].mouseButton = mouseButton;
}


void Input::setKeyState(sf::Keyboard::Key key, bool state) {
	keys[key] = state ? ButtonState::JUST_PRESSED : ButtonState::JUST_RELEASED;
}

void Input::setMouseState(sf::Mouse::Button button, bool state) {
	ButtonState buttonState = state ? ButtonState::JUST_PRESSED : ButtonState::JUST_RELEASED;
	switch (button) {
	case sf::Mouse::Button::Left:
		mouse.left = buttonState; break;
	case sf::Mouse::Button::Middle:
		mouse.middle = buttonState; break;
	case sf::Mouse::Button::Right:
		mouse.right = buttonState; break;
	}
}

void Input::setMousePosition(int x, int y) {
	mouse.lastX = mouse.x; mouse.lastY = mouse.y;
	mouse.x = x; mouse.y = y;
}

// GETTERS

Input::ButtonState Input::getActionState(Action action) {
	LogicalAction logicalAction = actionMap[action];
	
	if (logicalAction.usesKey) { return keys[logicalAction.key]; }
	if (logicalAction.usesMouseButton) {
		if (logicalAction.mouseButton == sf::Mouse::Left) { return mouse.left; }
		if (logicalAction.mouseButton == sf::Mouse::Middle) { return mouse.middle; }
		if (logicalAction.mouseButton == sf::Mouse::Right) { return mouse.right; }
	}
	return ButtonState::NULL_STATE;
}


Vector2 Input::getMousePos() { return Vector2(mouse.x, mouse.y); }

bool Input::isActionJustPressed(Action action) {
	ButtonState state = getActionState(action);
	return state == ButtonState::JUST_PRESSED;
}
bool Input::isActionJustReleased(Action action) {
	ButtonState state = getActionState(action);
	return state == ButtonState::JUST_RELEASED;
}
bool Input::isActionDown(Action action) {
	ButtonState state = getActionState(action);
	return state == ButtonState::JUST_PRESSED || state == ButtonState::HELD;
}