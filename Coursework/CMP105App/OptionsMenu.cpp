#include "OptionsMenu.h"

OptionsMenu::OptionsMenu(WindowOwner* owner) : MenuWindow(owner,100,90, 80, 100, "OPTIONS", {"CONTROLS","CREDITS"},70,20) {}
OptionsMenu::OptionsMenu() : OptionsMenu(nullptr) {}

void OptionsMenu::onButtonPressed(std::string buttonIdentifier) {}