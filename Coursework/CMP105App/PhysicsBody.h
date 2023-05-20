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

	bool shouldMaintainFullMomentum = false;
	float momentumTransferThreshold = 200;

	Vector2 gravityVector;

	// Mass in kg
	float mass; float inverseMass; // We use pre-calculated inverse mass both because it is cheaper and because it lets us easily represent infinite-mass bodies
	// Inertia tensor (moment of inertia) in kg/m^2
	//float inertiaTensor; float inverseInertiaTensor;

	// Elasticity (coefficient of restitution) ranging from 0 to 1
	float elasticity;
	// Roughness ranging from 0 to 1
	float roughness;

	// Linear velocity in pixels per second
	Vector2 velocity;
	// Angular velocity in pixels per second
	//double angularVelocity;

	struct Force { Vector2 vector; Vector2 point; };
	std::vector<Force> thisFrameForces;

	std::vector<Vector2> groundedVectors;

	Vector2 calculateResultant(std::vector<Force> forces) const; // Seperated into its own function because it's needed twice in physicsUpdate

public:
	PhysicsBody(float mass, float elasticity, float roughness, bool useGravity);
	PhysicsBody(float mass, float elasticity, float roughness);
	PhysicsBody(float mass);
	PhysicsBody(bool useGravity);
	PhysicsBody();

	void applyForce(Vector2 force, Vector2 point);
	void applyForce(Vector2 force);

	void physicsUpdate(float delta);

	float getMass() const; float getInverseMass() const;
	float getElasticity() const;
	float getRoughness() const;
	Vector2 getVelocity() const;
	//float getAngularVelocity() const;

	void setMass(float newMass);
	//void setAngularMass(float newAngularMass);
};

