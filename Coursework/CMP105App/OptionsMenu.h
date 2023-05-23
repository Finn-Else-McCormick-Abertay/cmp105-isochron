#pragma once

#include "MenuWindow.h"

class OptionsMenu : public MenuWindow {
public:
	OptionsMenu(WindowOwner*);
	OptionsMenu();

	void onButtonPressed(std::string buttonIdentifier) override;
};