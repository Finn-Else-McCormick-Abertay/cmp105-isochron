#include "Global.h"
#include "Level.h"

int main()
{
	//Create the window
	sf::RenderWindow window(sf::VideoMode(1200, 675), "ISOCHRON");

	// Initialise systems
	ResourceManager resourceManager; global::resourceManager = &resourceManager;

	Input input = Input(); global::input = &input;
	ObjectManager objectManager = ObjectManager(); global::objectManager = &objectManager;

	// Initialise objects for delta time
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

		// Call tick functions on all ticked objects
		global::objectManager->process(deltaTime);
		global::objectManager->render(&window);

		//Process input events for the window
		global::input->update(&window);
	}
}