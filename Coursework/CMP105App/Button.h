#pragma once

#include "Global.h"

#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "SpriteContainer.h"
#include "NineRectContainer.h"
#include "BitmapText.h"

#include "SFML/Audio.hpp"

#include "Debug.h"

class ButtonCallbackReciever { public: virtual void onButtonPressed(std::string buttonIdentifier) = 0; };

class Button : public IInputListener, public sf::FloatRect, public NineRectContainer {

	ButtonCallbackReciever* callbackReciever;

	bool isHoveredOver, isPressed, isFocused;
	std::string identifier;

	sf::IntRect unpressed;
	sf::IntRect hover;
	sf::IntRect pressed;

	Vector2 rectOffset;
	struct { int left, top, right, bottom; } margins;

	BitmapText text;

	sf::Sound moveSound;
	sf::Sound confirmSound;

	void setUnpressed();
	void setHover();
	void setPressed();

	bool active;

protected: void repinChildren() override;
public:
	Button(int renderLayer, std::string buttonIdentifier, ButtonCallbackReciever* callbackReciever, std::string textureIdentifier, BitmapFont& font, sf::Color textColor, std::string buttonText, float left, float top, float width, float height, int texLeft, int texTop, int texWidth, int texHeight, int texLeftHover = -1, int texTopHover = -1, int texLeftPressed = -1, int texTopPressed = -1, int leftMargin = -1, int topMargin = -1, int rightMargin = -1, int bottomMargin = -1);

	void gainFocus();
	void loseFocus();
	void press();

	void setBounds(float left, float top, float width, float height) override;
	void setBounds(sf::FloatRect) override;

	void render(sf::RenderWindow* window) override;

	void handleRawInputEvent(sf::Event* event) override;

	bool isActive();
	void setActive(bool);
};