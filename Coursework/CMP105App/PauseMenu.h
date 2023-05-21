#pragma once

#include "MousePointer.h"
#include "MenuWindow.h"

class PauseListener;

class PauseMenu : public MenuWindow {
	MousePointer mouse;
public:
	PauseListener* owner;

	PauseMenu();

	void onButtonPressed(std::string buttonIdentifier);
};

class PauseListener : public IInputListener, public ITickedObject {
	bool isOpen = false; bool shouldClose = false;

	PauseMenu* menu;

public:
	PauseListener();
	~PauseListener();

	void open();
	void close();

	void handleAction(Action action, bool isHeld, float actionDelta) override;

	void update(float delta) override;
};