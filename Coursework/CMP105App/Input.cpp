#include "Input.h"

Input::Input() {
	// Add default bindings
	bind(sf::Keyboard::Key::Up, Action::UI_UP);
	bind(sf::Keyboard::Key::Down, Action::UI_DOWN);
	bind(sf::Keyboard::Key::Left, Action::UI_LEFT);
	bind(sf::Keyboard::Key::Right, Action::UI_RIGHT);
	bind(sf::Keyboard::Key::Enter, Action::UI_ENTER);
	bind(sf::Keyboard::Key::Escape, Action::UI_ESCAPE);

	bind(sf::Keyboard::Key::A, Action::RUN_LEFT);
	bind(sf::Keyboard::Key::D, Action::RUN_RIGHT);
	bind(sf::Keyboard::Key::S, Action::SLIDE);
	bind(sf::Keyboard::Key::Space, Action::JUMP);

	//bind(sf::Joystick::Axis::X, Action::RUN_LEFT);
	//bind(sf::Keyboard::Key::D, Action::RUN_RIGHT);
	//bind(sf::Keyboard::Key::S, Action::SLIDE);
	//bind(0, Action::JUMP);
}

void Input::update(sf::RenderWindow* window)
{
	for (auto& pair : mapping) {
		Action action = pair.first; Binding& binding = pair.second;
		if (binding.hasKey && sf::Keyboard::isKeyPressed(binding.key)) {
			global::objectManager->handleAction(action, heldKeys.contains(binding.key));
		}
		if (binding.hasMouseButton && sf::Mouse::isButtonPressed(binding.mouseButton)) {
			global::objectManager->handleAction(action, heldMouseButtons.contains(binding.mouseButton));
		}
		if (activeJoystick >= 0 && binding.hasControllerButton && sf::Joystick::isButtonPressed(activeJoystick, binding.controllerButton)) {
			global::objectManager->handleAction(action, heldControllerButtons.contains(binding.controllerButton));
		}
	}

	sf::Event event;
	while (window->pollEvent(event))
	{
		switch (event.type) {
		case sf::Event::KeyPressed:		heldKeys.insert(event.key.code);	break;
		case sf::Event::KeyReleased:	heldKeys.erase(event.key.code);		break;

		case sf::Event::MouseButtonPressed:		heldMouseButtons.insert(event.mouseButton.button);	break;
		case sf::Event::MouseButtonReleased:	heldMouseButtons.erase(event.mouseButton.button);	break;
		case sf::Event::MouseWheelScrolled:
		{
			sf::Mouse::Wheel wheel = event.mouseWheelScroll.wheel;
			if (mouseWheelBindings.contains(wheel)) {
				Action action = mouseWheelBindings[wheel];
				global::objectManager->handleAction(action, false, event.mouseWheelScroll.delta);
			}
		} break; // The weird extra brackets are to make wheel leave scope correctly

		case sf::Event::JoystickButtonPressed:	heldControllerButtons.insert(event.joystickButton.button);	break;
		case sf::Event::JoystickButtonReleased:	heldControllerButtons.erase(event.joystickButton.button);	break;
		case sf::Event::JoystickMoved:
			// -- TODO --
			break;
		case sf::Event::JoystickConnected:
			activeJoystick = event.joystickConnect.joystickId;
			break;
		case sf::Event::JoystickDisconnected:
			activeJoystick = -1;
			break;

		case sf::Event::MouseEntered: global::objectManager->getWindow().setMouseCursorVisible(false); break;
		case sf::Event::LostFocus:
			global::objectManager->handleAction(Action::TABBED_OUT,false,0);
			global::state->pauseAll();
			window->setMouseCursorVisible(true);
			break;
		case sf::Event::GainedFocus:
			global::state->unpauseAll();
			global::objectManager->handleAction(Action::TABBED_IN, false, 0);
			window->setMouseCursorVisible(false);
			break;
		case sf::Event::Closed:
			window->close();
			break;
		}
		global::objectManager->handleRawInputEvent(&event); // Handle raw input for all listeners
	}
}


void Input::bind(sf::Keyboard::Key bind, Action action) { keyBindings[bind] = action; mapping[action].key = bind; mapping[action].hasKey = true; }
void Input::bind(sf::Joystick::Axis bind, Action action) { controllerAxisBindings[bind] = action; mapping[action].controllerAxis = bind; mapping[action].hasControllerAxis = true; }
void Input::bind(int bind, Action action) { controllerButtonBindings[bind] = action; mapping[action].controllerButton = bind; mapping[action].hasControllerButton = true; }
void Input::bind(sf::Mouse::Button bind, Action action) { mouseButtonBindings[bind] = action; mapping[action].mouseButton = bind; mapping[action].hasMouseButton = true; }
void Input::bind(sf::Mouse::Wheel bind, Action action) { mouseWheelBindings[bind] = action; mapping[action].mouseWheel = bind; mapping[action].hasMouseWheel = true; }

void Input::unbind(sf::Keyboard::Key bind) { mapping[keyBindings[bind]].hasKey = false; keyBindings.erase(bind); }
void Input::unbind(sf::Joystick::Axis bind) { mapping[controllerAxisBindings[bind]].hasControllerAxis = false; controllerAxisBindings.erase(bind); }
void Input::unbind(int bind) { mapping[controllerButtonBindings[bind]].hasControllerButton = false; controllerButtonBindings.erase(bind); }
void Input::unbind(sf::Mouse::Button bind) { mapping[mouseButtonBindings[bind]].hasMouseButton = false; mouseButtonBindings.erase(bind); }
void Input::unbind(sf::Mouse::Wheel bind) { mapping[mouseWheelBindings[bind]].hasMouseWheel = false; mouseWheelBindings.erase(bind); }