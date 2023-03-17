#include "PhysicsObject.h"

PhysicsObject::PhysicsObject() {
	// Set defaults
	physicsPaused = false;
	mass = 1;
}

void PhysicsObject::physicsStep(float delta) {
	velocity += acceleration * delta; // This might be wrong -> are we double-applying delta?
	Vector2 position = getPosition();
	position += velocity * delta;
	setPosition(position);
}


void PhysicsObject::applyImpulse(Vector2 impulse) {
	acceleration += impulse;
}

// UNFINISHED
void PhysicsObject::applyForce(Vector2 force) {

}


double PhysicsObject::getMass() { return mass; }
Vector2 PhysicsObject::getVelocity() { return velocity; }
Vector2 PhysicsObject::getAcceleration() { return acceleration; }

void PhysicsObject::setMass(double newMass) { mass = newMass; }