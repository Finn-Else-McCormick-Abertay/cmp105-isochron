#include "MousePointer.h"

MousePointer::MousePointer() {
	//mouseSprite.setScale(0.2f, 0.2f);
	mouseSprite.setOverlay(true);
	addChild(&mouseSprite);
	setPosition(-100, -100); // off-screen, so it doesn't appear in the top left corner if the window opens with your cursor outside it
}

void MousePointer::handleRawInputEvent(sf::Event* event) {
	if (event->type == sf::Event::EventType::MouseMoved) {
		Vector2 mappedMousePos = global::objectManager->getWindow().mapPixelToCoords(sf::Vector2i(event->mouseMove.x, event->mouseMove.y), global::objectManager->getOverlayView());
		setPosition(mappedMousePos);
	}
	else if (event->type == sf::Event::EventType::MouseEntered || event->type == sf::Event::EventType::GainedFocus) {
		global::objectManager->getWindow().setMouseCursorVisible(false);
		mouseSprite.setVisible(true);
	}
	else if (event->type == sf::Event::EventType::MouseLeft || event->type == sf::Event::EventType::LostFocus) {
		global::objectManager->getWindow().setMouseCursorVisible(true);
		mouseSprite.setVisible(false);
	}
}