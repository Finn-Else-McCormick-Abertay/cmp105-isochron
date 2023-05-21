#include "MenuWindow.h"

MenuWindow::MenuWindow(float width, float height, std::string title, std::vector<std::string> buttonNames, float buttonWidth, float buttonHeight, float buttonGap) {

	sf::Color colourTop = sf::Color(228,80,47,200), colourBottom = sf::Color(212,25,78,200);
	float inset = 3;
	gradient = new PolygonContainer(50, {
		sf::Vertex({-width/2+inset,-height/2+inset},colourTop),		sf::Vertex({width/2-inset,-height/2+inset},colourTop),
		sf::Vertex({width/2-inset,height/2-inset},  colourBottom),	sf::Vertex({-width/2+inset,height/2-inset},colourBottom)
		}, true);
	addChild(gradient);
	nineRect = new NineRectContainer(100, TextureIdentifier::ui, { -width/2, -height/2, width, height }, { 0,48,88,80 }, 42,40,46,40);
	addChild(nineRect);

	BitmapFont* titleFont = global::resourceManager->getBitmapFont(BitmapFontIdentifier::nineteenEighty);
	sf::Color titleColour = sf::Color(245,215,20, 255);

	BitmapText textObject = BitmapText(*titleFont, title, titleColour);
	titleText = new BitmapTextContainer(110, textObject);
	titleText->setPosition(0, -height / 2 + textObject.getBounds().height);
	addChild(titleText);


	BitmapFont* buttonFont = global::resourceManager->getBitmapFont(BitmapFontIdentifier::gelatin);
	sf::Color buttonTextColour = sf::Color(212,25,78,255);

	int buttonCount = 0;
	for (std::string& name : buttonNames) {
		Button* button = new Button(110, name, this, TextureIdentifier::ui, *buttonFont, buttonTextColour, name, -buttonWidth/2, -buttonHeight/2, buttonWidth, buttonHeight, 8, 0, 8, 8, 16, 0, 24, 0, 2, 3, 2, 4);
		addChild(button);
		buttons.push_back(button);
		button->setPosition(0,buttonCount * (buttonHeight + buttonGap));
		buttonCount++;
	}
	float totalButtonHeight = buttonCount * buttonHeight + (buttonCount - 1) * buttonGap;
	for (Button* button : buttons) { button->move(0,-totalButtonHeight/2 + round(height/8)); }

	setPosition(global::objectManager->getOverlayView().getCenter());
}

MenuWindow::~MenuWindow() {
	delete nineRect; delete gradient; delete titleText;
	for (Button* button : buttons) { delete button; }
}


void MenuWindow::onButtonPressed(std::string buttonIdentifier) {}