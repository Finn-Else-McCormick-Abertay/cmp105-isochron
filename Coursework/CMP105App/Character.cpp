#include "Character.h"

Character::Character(float mass) : PhysicsBody(mass) {}
Character::Character() : Character(1) {}