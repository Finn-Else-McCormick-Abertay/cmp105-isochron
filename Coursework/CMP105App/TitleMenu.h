#pragma once

#include "MenuWindow.h"
#include "MousePointer.h"

#include "SpriteContainer.h"
#include "PolygonContainer.h"
#include "MusicContainer.h"
#include "ResourceMap.h"

class TitleMenu : public MenuWindow {
	MousePointer* mouse;

	SpriteContainer* titleGraphic;
	PolygonContainer* backgroundColour;

	MusicContainer* music;
public:
	TitleMenu();

	void onButtonPressed(std::string buttonIdentifier) override;
	void onClose() override;
};