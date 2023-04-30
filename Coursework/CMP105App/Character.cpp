#include "Character.h"

#include <iostream>

Character::Character(float mass) : PhysicsObject(mass) {}
Character::Character() : Character(1) {}

void Character::handleInput(sf::Event* event) {

}

void Character::update(float delta) {
	std::cout << getPosition().x << " " << getPosition().y << " | " << getVelocity().x << " " << getVelocity().y << " | " << getAcceleration().x << " " << getAcceleration().y << "\n";
	PhysicsObject::update(delta);
}