#include "Global.h"
#include "Level.h"

int main() {

	//Create the window
	sf::RenderWindow window(sf::VideoMode(1200, 675), "ISOCHRON");
	//window.setVerticalSyncEnabled(true);

	// Initialise systems
	// (These are on the heap as they took up too much space on the stack)
	global::resourceManager = new ResourceManager();
	global::input = new Input();
	global::objectManager = new ObjectManager();

	global::objectManager->setWindow(&window);

	{ // Game scope (all ticked objects must be defined inside here so they leave the stack before the objectManager is deleted)
		sf::Clock clock;
		float deltaTime;

		// -- temp --
		Level level;
		level.init();

		// Game Loop
		while (window.isOpen())
		{
			// Calculate delta time in seconds and restart the clock.
			deltaTime = clock.restart().asSeconds();

			level.update(deltaTime);

			// Call tick functions on all ticked objects
			global::objectManager->process(deltaTime);
			global::objectManager->render();

			//Process input events for the window
			global::input->update(&window);
		}
	}

	delete global::objectManager;
	delete global::resourceManager;
	delete global::input;
}