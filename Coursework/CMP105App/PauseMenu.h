#pragma once

#include "MenuWindow.h"
#include "MousePointer.h"
#include "OptionsMenu.h"

class PauseMenu : public MenuWindow, public WindowOwner {
	MousePointer mouse;

	OptionsMenu* optionsMenu;

public:
	PauseMenu(WindowOwner* owner);
	~PauseMenu();

	void onButtonPressed(std::string buttonIdentifier) override;
	void returnFrom(MenuWindow* window) override;
};

class PauseListener : public IInputListener, public ITickedObject, public WindowOwner {
	bool isOpen; bool shouldClose; bool firstFrame;

	PauseMenu* menu;

public:
	PauseListener();
	~PauseListener();

	void open();
	void close();

	void handleAction(Action action, bool isHeld, float actionDelta) override;
	void returnFrom(MenuWindow*) override;

	void update(float delta) override;
};