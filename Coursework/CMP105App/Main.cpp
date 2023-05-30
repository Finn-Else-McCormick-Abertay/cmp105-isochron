#include "Global.h"
#include "Level.h"
#include "TitleMenu.h"

int main() {

	//Create the window
	sf::RenderWindow window(sf::VideoMode(1920, 1080,0), "ISOCHRON", sf::Style::None);
	//window.setVerticalSyncEnabled(true);

	// Initialise systems
	// (These are on the heap as they took up too much space on the stack)
	global::resourceManager = new ResourceManager();
	global::input = new Input();
	global::objectManager = new ObjectManager();
	global::state = new GameState();

	global::objectManager->setWindow(&window);
	int overlayScale = 20; sf::View screenView = sf::View(sf::FloatRect(0, 0, 16 * overlayScale, 9 * overlayScale));
	global::objectManager->setOverlayView(&screenView);

	{ // Game scope (all ticked objects must be defined inside here so they leave the stack before the objectManager is deleted)
		sf::Clock clock;
		float deltaTime;

		TitleMenu titleMenu;
		global::state->setPauseFlag(PauseFlag::UPDATE);
		PauseListener pauseListener;
		Level level;

		// Game Loop
		while (window.isOpen()) {
			// Calculate delta time in seconds and restart the clock.
			deltaTime = clock.restart().asSeconds();

			// Call update and physicsUpdate functions on all ticked objects
			if (!global::state->testPauseFlag(PauseFlag::UPDATE))  {
				global::objectManager->process(deltaTime);
				if (!global::state->testPauseFlag(PauseFlag::PHYSICS)) { global::objectManager->physicsProcess(deltaTime); }
			}
			if (!global::state->testPauseFlag(PauseFlag::UI))	   { global::objectManager->uiProcess(deltaTime); }

			// Call render functions on all rendered objects
			if (!global::state->testPauseFlag(PauseFlag::RENDER)) { global::objectManager->render(); }

			//Process input events for the window
			global::input->update(&window);
		}
	}

	delete global::objectManager;
	delete global::resourceManager;
	delete global::input;
	delete global::state;
}