#include "TitleMenu.h"

TitleMenu::TitleMenu() : MenuWindow(nullptr, 80, 50, 75, 45, "", { "Play","Quit" }, 58, 15) {
	move(0, 30);

	mouse = new MousePointer;
	music = new MusicContainer(MusicIdentifier::titleMusic);
	music->play();

	titleGraphic = new SpriteContainer(85, TextureIdentifier::title);
	addChild(titleGraphic);
	titleGraphic->setPosition(0, -50);
	titleGraphic->setOverlay(true);

	backgroundColour = new PolygonContainer(10, {
		{Vector2(-300,-200),sf::Color::Black}, {Vector2(300,-200),sf::Color::Black}
		,{Vector2(300,200),sf::Color::Black} ,{Vector2(-300,200),sf::Color::Black} }, true);
	addChild(backgroundColour);
	backgroundColour->setPosition(0, 0);
}

void TitleMenu::onButtonPressed(std::string buttonIdentifier) {
	if (!isActive()) { return; }

	if (buttonIdentifier == "Play") {
		global::state->setInGame(true);
		global::state->clearPauseFlag(PauseFlag::UPDATE);
		setActive(false); hide();
		delete mouse;
		delete titleGraphic;
		delete backgroundColour;
		delete music;
	}
	else if (buttonIdentifier == "Quit") { global::objectManager->getWindow().close(); }
}

void TitleMenu::onClose() {}