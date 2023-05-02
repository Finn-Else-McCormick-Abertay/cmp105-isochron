#pragma once

#include "Constants.h"
#include "GameObject.h"

#include "Vector2.h"
#include <vector>

#define _USE_MATH_DEFINES
#include <math.h>

class DynamicBody : public GameObject, public IPhysicsObject {
protected:
	bool physicsPaused;
	bool useGravity;

	// Mass in kg
	double mass;
	// Angular mass (moment of inertia) in kg/m^2
	//double angularMass;

	// Linear velocity in pixels per second
	Vector2 velocity;
	// Angular velocity in pixels per second
	//double angularVelocity;

	std::vector<std::pair<Vector2, Vector2>> thisFrameForces;

public:
	DynamicBody(double mass, bool useGravity);
	DynamicBody(double mass);
	DynamicBody(bool useGravity);
	DynamicBody();

	void applyForce(Vector2 force, Vector2 point);
	void applyForce(Vector2 force);

	void physicsUpdate(float delta);

	double getMass();
	Vector2 getVelocity();
	//double getAngularVelocity();

	void setMass(double newMass);
	//void setAngularMass(double newAngularMass);
};

