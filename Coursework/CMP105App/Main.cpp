#include "Global.h"
#include "Level.h"

int main()
{
	//Create the window
	sf::RenderWindow window(sf::VideoMode(1200, 675), "ISOCHRON");

	// Initialise systems
	Input input; global::input = &input;
	Manager manager; global::manager = &manager;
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
		global::manager->process(deltaTime);
		global::manager->render(&window);

		//Process input events for the window
		global::input->update(&window, &manager); //Input can't use global because then it is loaded before the things it relys on and everything implodes
	}

}