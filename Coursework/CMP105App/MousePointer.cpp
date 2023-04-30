#include "MousePointer.h"

MousePointer::MousePointer() {
	mouseSprite = SpriteContainer("gfx/mushroom.png");
	mouseSprite.setScale(0.2, 0.2);
	mouseSprite.setRenderLayer(255);
	addChild(&mouseSprite);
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

void MousePointer::render(sf::RenderWindow* window) {
	window->setMouseCursorVisible(!hideDefaultCursor);
}