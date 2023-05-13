#include "MousePointer.h"

MousePointer::MousePointer() {
	mouseSprite.setScale(0.2f, 0.2f);
	addChild(&mouseSprite);
	setPosition(-100, -100); // off-screen, so it doesn't appear in the top left corner if the window opens with your cursor outside it
}

void MousePointer::handleInputEvent(sf::Event* event) {
	if (event->type == sf::Event::EventType::MouseMoved) {
		setPosition(event->mouseMove.x, event->mouseMove.y);
	}
	else if (event->type == sf::Event::EventType::MouseEntered || event->type == sf::Event::EventType::GainedFocus) {
		hideDefaultCursor = true;
		mouseSprite.setVisible(true);
	}
	else if (event->type == sf::Event::EventType::MouseLeft || event->type == sf::Event::EventType::LostFocus) {
		hideDefaultCursor = false;
		mouseSprite.setVisible(false);
	}
}

void MousePointer::render(sf::RenderWindow* window) { window->setMouseCursorVisible(!hideDefaultCursor); }