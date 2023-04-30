#include "PhysicsObject.h"

PhysicsObject::PhysicsObject(double mass) {
	// Set defaults
	physicsPaused = false;
	this->mass = mass;
}

PhysicsObject::PhysicsObject() : PhysicsObject(1) {}

void PhysicsObject::update(float delta) {
	velocity += (acceleration + thisFrameImpulse) * delta;
	setPosition( getPosition() + (velocity * delta) );

	thisFrameImpulse = Vector2();
}


void PhysicsObject::applyImpulse(Vector2 impulse) {
	thisFrameImpulse += impulse;
}

void PhysicsObject::applyForce(Vector2 force) {
	acceleration += force;
}



double PhysicsObject::getMass() { return mass; }
Vector2 PhysicsObject::getVelocity() { return velocity; }
Vector2 PhysicsObject::getAcceleration() { return acceleration; }

void PhysicsObject::setMass(double newMass) { mass = newMass; }