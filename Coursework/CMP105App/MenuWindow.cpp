#include "MenuWindow.h"

MenuWindow::MenuWindow(WindowOwner* owner, int renderDepth, int backgroundDepth, float width, float height, std::string title,
		std::vector<std::string> buttonNames, float buttonWidth, float buttonHeight, float buttonGap, bool horizontalButtons) {
	
	active = true; this->owner = owner;

	sf::Color colourTop = sf::Color(228,80,47,200), colourBottom = sf::Color(212,25,78,200);
	float inset = 3;
	gradient = new PolygonContainer(backgroundDepth, {
		sf::Vertex({-width/2+inset,-height/2+inset},colourTop),		sf::Vertex({width/2-inset,-height/2+inset},colourTop),
		sf::Vertex({width/2-inset,height/2-inset},  colourBottom),	sf::Vertex({-width/2+inset,height/2-inset},colourBottom)
		}, true);
	addChild(gradient);
	nineRect = new NineRectContainer(backgroundDepth+1, TextureIdentifier::ui, { -width/2, -height/2, width, height }, { 0,48,88,80 }, 42,40,46,40);
	addChild(nineRect);

	BitmapFont* titleFont = global::resourceManager->getBitmapFont(BitmapFontIdentifier::nineteenEighty);
	sf::Color titleColour = sf::Color(245,215,20, 255);

	BitmapText textObject = BitmapText(*titleFont, title, titleColour);
	titleText = new BitmapTextContainer(renderDepth, textObject);
	titleText->setPosition(0, -height / 2 + textObject.getBounds().height);
	addChild(titleText);

	BitmapFont* buttonFont = global::resourceManager->getBitmapFont(BitmapFontIdentifier::gelatin);
	sf::Color buttonTextColour = sf::Color(212,25,78,255);

	int buttonCount = 0;
	for (std::string& name : buttonNames) {
		Button* button = new Button(renderDepth, name, this, TextureIdentifier::ui, *buttonFont, buttonTextColour, name,
			-buttonWidth / 2, -buttonHeight / 2, buttonWidth, buttonHeight, 8, 0, 8, 8, 16, 0, 24, 0, 2, 3, 2, 4);
		buttons.push_back({ button, name });
		button->setPosition(0, buttonCount * ((horizontalButtons ? buttonWidth : buttonHeight) + buttonGap));
		addChild(button);
		buttonCount++;
	}
	float totalButtonHeight = (horizontalButtons) ? buttonHeight : buttonCount * buttonHeight + (buttonCount - 1) * buttonGap;
	for (auto& pair : buttons) { pair.first->move(0,-totalButtonHeight/2 + round(height/8)); }
	
	selectedButtonIndex = -1; this->horizontalButtons = horizontalButtons;

	setPosition(global::objectManager->getOverlayView().getCenter());
}
MenuWindow::~MenuWindow() {
	delete gradient; delete nineRect; delete titleText;
	for (auto& pair : buttons) { delete pair.first; }
}

void MenuWindow::handleAction(Action action, bool isHeld, float actionDelta) {
	if (!isActive() || isHeld) { return; }

	if (action == ((horizontalButtons) ? Action::UI_LEFT : Action::UI_UP)) {
		if (selectedButtonIndex == -1) { selectedButtonIndex = 0; }
		else {
			buttons.at(selectedButtonIndex).first->loseFocus(); selectedButtonIndex--;
			if (selectedButtonIndex < 0) { selectedButtonIndex += buttons.size(); }
		}
		buttons.at(selectedButtonIndex).first->gainFocus();
	}
	else if (action == ((horizontalButtons) ? Action::UI_RIGHT : Action::UI_DOWN)) {
		if (selectedButtonIndex == -1) { selectedButtonIndex = 0; }
		else {
			buttons.at(selectedButtonIndex).first->loseFocus(); selectedButtonIndex++;
			if (selectedButtonIndex >= buttons.size()) { selectedButtonIndex = 0; }
		}
		buttons.at(selectedButtonIndex).first->gainFocus();
	}
	else if (action == Action::UI_ENTER && selectedButtonIndex >= 0 && selectedButtonIndex < buttons.size()) {
		buttons.at(selectedButtonIndex).first->press();
	}
	else if (action == Action::UI_ESCAPE) { onClose(); }
}

void MenuWindow::onClose() { setActive(false); setVisible(false); if (owner != nullptr) { owner->returnFrom(this); } }


bool MenuWindow::isActive() { return active; }
void MenuWindow::setActive(bool newActive) { active = newActive; for (auto& pair : buttons) { pair.first->setActive(newActive); } }