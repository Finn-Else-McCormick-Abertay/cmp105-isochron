#include "MousePointer.h"

MousePointer::MousePointer() {
	mouseSprite.setOverlay(true);
	mouseSprite.setOrigin(0, 0);
	addChild(&mouseSprite);
	setPosition(-100, -100);
}

void MousePointer::handleRawInputEvent(sf::Event* event) {
	if (event->type == sf::Event::EventType::MouseMoved) {
		Vector2 mappedMousePos = global::objectManager->getWindow().mapPixelToCoords(sf::Vector2i(event->mouseMove.x, event->mouseMove.y), global::objectManager->getOverlayView());
		setPosition(mappedMousePos);
	}
	else if (event->type == sf::Event::EventType::MouseEntered || event->type == sf::Event::EventType::GainedFocus) {
		mouseSprite.setVisible(true);
	}
	else if (event->type == sf::Event::EventType::MouseLeft || event->type == sf::Event::EventType::LostFocus) {
		mouseSprite.setVisible(false);
	}
}