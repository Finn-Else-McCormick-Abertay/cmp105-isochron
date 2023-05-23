#include "Button.h"

Button::Button(int renderLayer, std::string buttonIdentifier, ButtonCallbackReciever* callbackReciever,
			std::string textureIdentifier, BitmapFont& font, sf::Color textColor, std::string buttonText,
			float left, float top, float width, float height,
			int texLeft, int texTop, int texWidth, int texHeight,
			int texLeftHover, int texTopHover, int texLeftPressed, int texTopPressed,
			int leftMargin, int topMargin, int rightMargin, int bottomMargin) :
	NineRectContainer(renderLayer,textureIdentifier,left,top,width,height,texLeft,texTop,texWidth,texHeight,leftMargin,topMargin,rightMargin,bottomMargin) {

	active = true;

	this->callbackReciever = callbackReciever; identifier = buttonIdentifier;
	isHoveredOver = false; isPressed = false; isFocused = false;
	
	text = BitmapText(font, buttonText, textColor);

	texLeftHover	= (texLeftHover == -1)	? texLeft	: texLeftHover;
	texTopHover		= (texTopHover == -1)	? texTop	: texTopHover;
	texLeftPressed	= (texLeftPressed == -1)? texLeft	: texLeftPressed;
	texTopPressed	= (texTopPressed == -1)	? texTop	: texTopPressed;

	unpressed = { texLeft,texTop,texWidth,texHeight };
	hover = { texLeftHover,texTopHover,texWidth,texHeight };
	pressed = { texLeftPressed,texTopPressed,texWidth,texHeight };

	leftMargin = (leftMargin == -1) ? 0 : leftMargin;
	topMargin = (topMargin == -1) ? leftMargin : topMargin;
	rightMargin = (rightMargin == -1) ? leftMargin : rightMargin;
	bottomMargin = (bottomMargin == -1) ? topMargin : bottomMargin;

	margins = { leftMargin,topMargin,rightMargin,bottomMargin };

	moveSound.setBuffer(*global::resourceManager->getSoundBuffer(SoundBufferIdentifier::menuMove));
	moveSound.setVolume(100); moveSound.setRelativeToListener(true);
	confirmSound.setBuffer(*global::resourceManager->getSoundBuffer(SoundBufferIdentifier::menuConfirm));
	confirmSound.setVolume(100); confirmSound.setRelativeToListener(true);

	setBounds(left, top, width, height);
	setUnpressed();
}


void Button::setUnpressed() { setTextureBounds(unpressed, margins.left, margins.top, margins.right, margins.bottom); }
void Button::setHover() { setTextureBounds(hover, margins.left, margins.top, margins.right, margins.bottom); }
void Button::setPressed() { setTextureBounds(pressed,margins.left,margins.top,margins.right,margins.bottom); }

void Button::gainFocus() { isFocused = true; moveSound.play(); if (!isPressed) { setHover(); } }
void Button::loseFocus() { isFocused = false; if (!isPressed && !isHoveredOver) { setUnpressed(); } }
void Button::press() { callbackReciever->onButtonPressed(identifier); confirmSound.play(); }

void Button::repinChildren() {
	NineRectContainer::repinChildren();
	Vector2 pos = getPosition();
	text.setPosition(pos); // Rotation doesn't really work cause of the rect and it's UI anyway so I'm ignoring it
	left = pos.x + rectOffset.x; top = pos.y + rectOffset.y;
}

void Button::setBounds(float left, float top, float width, float height) {
	NineRectContainer::setBounds(left, top, width, height);
	rectOffset.x = left; rectOffset.y = top;
	this->width = width, this->height = height;
	repinChildren();
}
void Button::setBounds(sf::FloatRect newRect) { setBounds(newRect.left, newRect.top, newRect.width, newRect.height); }



void Button::render(sf::RenderWindow* window) {
	if (isVisible()) {
		NineRectContainer::render(window);
		window->draw(text);
	}
}


void Button::handleRawInputEvent(sf::Event* event) {
	if (!active) { return; }

	switch (event->type) {
	case sf::Event::MouseMoved:
	{
		bool hover = contains(global::objectManager->getWindow().mapPixelToCoords({ event->mouseMove.x, event->mouseMove.y }, global::objectManager->getOverlayView()));
		if (!isPressed) { if (!isHoveredOver && hover) { setHover(); moveSound.play(); } else if (isHoveredOver && !hover && !isFocused) { setUnpressed(); } }
		isHoveredOver = hover;
	}
		break;
	case sf::Event::MouseButtonPressed:
		isHoveredOver = contains(global::objectManager->getWindow().mapPixelToCoords({ event->mouseButton.x, event->mouseButton.y }, global::objectManager->getOverlayView()));
		isPressed = isHoveredOver; if (isPressed) { setPressed(); }
		break;
	case sf::Event::MouseButtonReleased:
		isHoveredOver = contains(global::objectManager->getWindow().mapPixelToCoords({ event->mouseButton.x, event->mouseButton.y }, global::objectManager->getOverlayView()));
		isPressed = false;
		if (isHoveredOver) { setHover(); press(); } else if (isFocused) { setHover(); } else { setUnpressed(); }
		break;
	}
}

bool Button::isActive() { return active; }
void Button::setActive(bool newActive) { active = newActive; if (!active) { setUnpressed(); } else if (isHoveredOver) { setHover(); } }