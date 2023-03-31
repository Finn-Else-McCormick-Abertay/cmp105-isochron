#include "Vector2.h"

Vector2::Vector2(sf::Vector2f vec) : sf::Vector2f(vec) {}
Vector2::Vector2() : sf::Vector2f(0, 0) {}

Vector2 Vector2::normalised() {
	float mag = magnitude(); Vector2 normalised = Vector2(x, y);
	if (mag != 0) { normalised /= mag; }
	return normalised;
}

double Vector2::magnitude() { return sqrt(pow(x,2)+pow(y,2)); }