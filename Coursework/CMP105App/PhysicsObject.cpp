#include "PhysicsObject.h"

PhysicsObject::PhysicsObject(double mass) {
	// Set defaults
	physicsPaused = false;
	this->mass = mass;
}

PhysicsObject::PhysicsObject() : PhysicsObject(1) {}

/*
void PhysicsObject::physicsUpdate(float delta) {
	velocity += (acceleration + thisFrameForces) * delta;
	acceleration += thisFrameForces * delta; // Acceleration is retained between steps, so we can't apply constant forces in full every step
	setPosition( getPosition() + (velocity * delta) );

	thisFrameForces = Vector2();
}
*/


void PhysicsObject::applyImpulse(Vector2 impulse) {
	acceleration += impulse;
}

void PhysicsObject::applyForce(Vector2 force) {
	thisFrameForces += force;
}


double PhysicsObject::getMass() { return mass; }
Vector2 PhysicsObject::getVelocity() { return velocity; }
Vector2 PhysicsObject::getAcceleration() { return acceleration; }

void PhysicsObject::setMass(double newMass) { mass = newMass; }