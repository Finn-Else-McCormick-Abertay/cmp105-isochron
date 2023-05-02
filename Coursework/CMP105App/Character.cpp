#include "Character.h"

Character::Character(float mass) : DynamicBody(mass) {}
Character::Character() : Character(1) {}

void Character::handleInputEvent(sf::Event* event) {
}

void Character::update(float delta) {
	DynamicBody::update(delta);
}