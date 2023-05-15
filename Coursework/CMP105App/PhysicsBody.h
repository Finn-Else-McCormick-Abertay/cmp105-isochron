#pragma once

#include "Constants.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "Collider.h"

#include "Vector2.h"
#include <vector>

#define _USE_MATH_DEFINES
#include <math.h>

class PhysicsBody : public TreeNode, public Collider, public IPhysicsObject {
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
	PhysicsBody(double mass, bool useGravity);
	PhysicsBody(double mass);
	PhysicsBody(bool useGravity);
	PhysicsBody();

	void applyForce(Vector2 force, Vector2 point);
	void applyForce(Vector2 force);

	void physicsUpdate(float delta);

	void onCollide(Collider* collider, CollisionLayer layer);

	double getMass();
	Vector2 getVelocity();
	//double getAngularVelocity();

	void setMass(double newMass);
	//void setAngularMass(double newAngularMass);
};

