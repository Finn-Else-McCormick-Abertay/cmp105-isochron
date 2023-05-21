#include "PauseMenu.h"

PauseListener::PauseListener() : ITickedObject(true) { menu = nullptr; };
PauseListener::~PauseListener() { if (menu != nullptr) { delete menu; } };

void PauseListener::open() {
	global::state->setPauseFlag(PauseFlag::UPDATE); isOpen = true; shouldClose = false;
	menu = new PauseMenu();
	menu->owner = this;
}

void PauseListener::close() { shouldClose = true; } // Queue deletion (this is necesary so PauseMenu can call this without causing a crash)

void PauseListener::handleAction(Action action, bool isHeld, float actionDelta) {
	if (isHeld || global::state->testPauseFlag(PauseFlag::UI)) { return; }
	switch (action) {
	case Action::TABBED_OUT: close(); break;
	case Action::TABBED_IN: if (isOpen) { open(); } break;
	case Action::UI_ESCAPE: if (global::state->testPauseFlag(PauseFlag::UPDATE)) { close();	} else { open(); } break;
	}
}

void PauseListener::update(float delta) {
	if (isOpen && shouldClose) {
		if (menu != nullptr) { delete menu; } isOpen = false;
		global::state->clearPauseFlag(PauseFlag::UPDATE);
	}
}


PauseMenu::PauseMenu() : MenuWindow(70, 70, "PAUSED", { "Resume","Options","Quit" }, 58, 15) { owner = nullptr; }

void PauseMenu::onButtonPressed(std::string buttonIdentifier) {
	if (buttonIdentifier == "Resume") { owner->close();	}
	else if (buttonIdentifier == "Options") { }
	else if (buttonIdentifier == "Quit") { global::objectManager->getWindow().close(); }
}