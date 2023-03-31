#include "Global.h"
#include "Level.h"

// Initialisations for externed global variables from Global.h
Input* global::input; Manager* global::manager;

int main()
{
	//Create the window
	sf::RenderWindow window(sf::VideoMode(1200, 675), "ISOCHRON");

	// Initialise systems
	Input input = Input(); global::input = &input;
	Manager manager = Manager(); global::manager = &manager;
	//GameState state; global::state = &state;
	//AudioManager audioManager;

	// Initialise objects for delta time
	sf::Clock clock;
	float deltaTime;

	GameObject object;

	// Game Loop
	while (window.isOpen())
	{
		// Calculate delta time in seconds and restart the clock.
		deltaTime = clock.restart().asSeconds();

		// Call tick functions on all ticked objects
		global::manager->process(deltaTime);
		global::manager->render(&window);

		//Process input events for the window
		global::input->update(&window, global::manager); //Input can't use global because then it is loaded before the things it relys on and everything implodes
	}
}