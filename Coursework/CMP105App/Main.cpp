#include "Global.h"
#include "Level.h"

// Initialisations for externed global variables from Global.h
Input* global::input; ObjectManager* global::objectManager;

int main()
{
	//Create the window
	sf::RenderWindow window(sf::VideoMode(1200, 675), "ISOCHRON");

	// Initialise systems
	Input input = Input(); global::input = &input;
	ObjectManager objectManager = ObjectManager(); global::objectManager = &objectManager;
	//GameState state; global::state = &state;
	//AudioManager audioManager;

	// Initialise objects for delta time
	sf::Clock clock;
	float deltaTime;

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