#pragma once
#include "GameObject.h"
#include "Vector2.h"

class PhysicsObject : public GameObject {
public:
	PhysicsObject(double mass);
	PhysicsObject();

	// Should be called after update so changes to velocity, acceleration etc already have been made
	void physicsUpdate(float delta);

	// Instantaneous change to momentum (for collisions)
	void applyImpulse(Vector2 impulse);
	// Change to momentum over the time of the physics step
	void applyForce(Vector2 force);

	double getMass();
	Vector2 getVelocity();
	Vector2 getAcceleration();

	void setMass(double newMass);

	static struct {
		const int METRE_IN_PIXELS = 15;
		const Vector2 GRAVITY = Vector2(0,9.8);
	} PHYSICS_CONSTANTS;

protected:
	bool physicsPaused;

	// Mass in kg
	double mass;
	// Velocity in pixels per second
	Vector2 velocity;
	// Acceleration in pixels per second^2
	Vector2 acceleration;

private:
	Vector2 thisFrameForces;
};

