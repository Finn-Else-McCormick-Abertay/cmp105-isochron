#pragma once

#include <SFML/Graphics.hpp>

class Vector2 : public sf::Vector2f {
public:
	using sf::Vector2f::Vector2; // Inherit all constructors
	Vector2(sf::Vector2f vec);
	Vector2();

	double magnitude();
	Vector2 normalised();
};
