#include "Character.h"

Character::Character(float mass) : DynamicBody(mass) {}
Character::Character() : Character(1) {}