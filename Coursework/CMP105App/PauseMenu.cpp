#include "PauseMenu.h"

PauseMenu::PauseMenu(WindowOwner* owner) : MenuWindow(owner, 80,50, 70, 70, "PAUSED", { "Resume","Options","Quit" }, 58, 15) {
	optionsMenu = new OptionsMenu(this);
	optionsMenu->hide(); optionsMenu->setActive(false);
}
PauseMenu::~PauseMenu() { delete optionsMenu; }

void PauseMenu::onButtonPressed(std::string buttonIdentifier) {
	if (!isActive()) { return; }

	if (buttonIdentifier == "Resume") { onClose();	}
	else if (buttonIdentifier == "Options") {
		this->setActive(false);
		optionsMenu->show(); optionsMenu->setActive(true);
	}
	else if (buttonIdentifier == "Quit") { global::objectManager->getWindow().close(); }
}

void PauseMenu::returnFrom(MenuWindow* window) {
	if (window == optionsMenu) { optionsMenu->hide(); optionsMenu->setActive(false); }
	this->setActive(true);
}



PauseListener::PauseListener() : ITickedObject(true) { menu = nullptr; isOpen = false; shouldClose = false; firstFrame = false; };
PauseListener::~PauseListener() { if (menu != nullptr) { delete menu; } };


void PauseListener::open() {
	global::state->setPauseFlag(PauseFlag::UPDATE); isOpen = true; firstFrame = true;
	menu = new PauseMenu(this); // This is done with new and delete so the listener can stay in memory without the whole menu always needing to be loaded
	menu->setActive(false);
}

void PauseListener::close() { shouldClose = true; } // Queue deletion (this is necesary so PauseMenu can call this without causing a crash)


void PauseListener::handleAction(Action action, bool isHeld, float actionDelta) {
	if (isHeld || global::state->testPauseFlag(PauseFlag::UI) || !global::state->isInGame()) { return; }

	if (!isOpen && action == Action::UI_ESCAPE) { open(); }
	//if (isOpen && (action == Action::TABBED_OUT || action == Action::UI_ESCAPE)) { close(); }
	//else if (action == Action::UI_ESCAPE || (isOpen && action == Action::TABBED_IN)) { open(); }
}

// We can ignore the window being passed (that's only there for WindowOwners with multiple subwindows)
void PauseListener::returnFrom(MenuWindow*) { close(); }

void PauseListener::update(float delta) {
	if (isOpen) {
		if (shouldClose) {
			isOpen = false; shouldClose = false;
			if (menu != nullptr) { delete menu; }
			global::state->clearPauseFlag(PauseFlag::UPDATE);
		}
		else if (firstFrame) {
			// Delays activation of pause menu by one frame so it doesn't pick up the same UI_ESCAPE action which opened it and immediately close.
			firstFrame = false;
			menu->setActive(true);
		}
	}
}