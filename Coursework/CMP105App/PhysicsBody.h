#pragma once

#include "Constants.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "Collider.h"

#include "Vector2.h"
#include <vector>
#define _USE_MATH_DEFINES
#include <math.h>

#include "Debug.h"

class PhysicsBody : public Collider, public IPhysicsObject {
protected:
	bool physicsPaused;
	bool useGravity;

	Vector2 gravityVector;

	// Mass in kg
	float mass; float inverseMass; // We use pre-calculated inverse mass both because it is cheaper and because it lets us easily represent infinite-mass bodies
	// Inertia tensor (moment of inertia) in kg/m^2
	//float inertiaTensor; float inverseInertiaTensor;

	// Elasticity (coefficient of restitution)
	float elasticity;

	// Linear velocity in pixels per second
	Vector2 velocity;
	// Angular velocity in pixels per second
	//double angularVelocity;

	std::vector<std::pair<Vector2, Vector2>> thisFrameForces;

	Vector2 calculateResultant(std::vector<std::pair<Vector2, Vector2>> forces) const; // Seperated into its own function because it's needed twice in physicsUpdate

public:
	PhysicsBody(float mass, float elasticity, bool useGravity);
	PhysicsBody(float mass, float elasticity);
	PhysicsBody(float mass);
	PhysicsBody(bool useGravity);
	PhysicsBody();

	void applyForce(Vector2 force, Vector2 point);
	void applyForce(Vector2 force);

	void physicsUpdate(float delta);

	//void onCollide(Collider* collider, CollisionLayer layer, Vector2& normal) override;

	float getMass(); float getInverseMass();
	float getElasticity();
	Vector2 getVelocity() const;
	//float getAngularVelocity();

	void setMass(float newMass);
	//void setAngularMass(float newAngularMass);
};

