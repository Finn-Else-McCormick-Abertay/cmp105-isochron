#pragma once
#include "GameObject.h"
#include "Vector.h"

class PhysicsObject : public GameObject {
public:
	PhysicsObject();

	// Should be called after update so changes to velocity, acceleration etc already have been made
	void physicsStep(float delta);

	// Instantaneous change to momentum
	void applyImpulse(Vector2 impulse);
	// Change to momentum over the time of the physics step
	void applyForce(Vector2 force);

	double getMass();
	Vector2 getVelocity();
	Vector2 getAcceleration();

	void setMass(double newMass);

protected:
	bool physicsPaused;

	// Mass in kg
	double mass;
	// Velocity in pixels per second
	Vector2 velocity;
	// Acceleration in pixels per second^2
	Vector2 acceleration;
};

