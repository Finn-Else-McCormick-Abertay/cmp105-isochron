#pragma once

#include "Constants.h"
#include "TreeNode.h"
#include "ObjectInterfaces.h"
#include "Collider.h"

#include "Vector2.h"
#include <vector>
#define _USE_MATH_DEFINES
#include <math.h>
#include <unordered_map>

#include "Debug.h"

class PhysicsBody : public Collider, public IPhysicsObject {
protected:
	bool useGravity; Vector2 gravityVector;

	// Mass in kg
	float mass; float inverseMass; // We use pre-calculated inverse mass both because it is cheaper and because it lets us easily represent infinite-mass bodies
	// Inertia tensor (moment of inertia) in kg/m^2
	//float inertiaTensor; float inverseInertiaTensor;

	// Elasticity (coefficient of restitution) ranging from 0 to 1
	float elasticity;

	float staticFrictionCoefficient = 0.8;
	float kinematicFrictionCoefficient = 0.4;

	// Linear velocity in pixels per second
	Vector2 velocity;
	Vector2 acceleration;
	// Angular velocity in pixels per second
	//float angularVelocity;

	std::vector<Vector2> thisFrameForces;
	std::vector<Vector2> thisFrameImpulses;
	std::unordered_map<Collider*, CollisionInfo> thisFrameCollisions;
	std::vector<Vector2> groundedVectors;

	Vector2 calculateResultant(std::vector<Vector2> forces) const; // Seperated into its own function because it's needed twice in physicsUpdate

	void respondToCollisions(std::unordered_map<Collider*, CollisionInfo>& collisions);

	virtual void specialCollisionResponse(Vector2 relativeVelocity, Vector2 normal, float impulseStrength, CollisionInfo& info);

public:
	PhysicsBody(float mass, float staticFriction, float kinematicFriction, float elasticity, bool useGravity);
	PhysicsBody(float mass, float staticFriction, float kinematicFriction, float elasticity);
	PhysicsBody(float mass);
	PhysicsBody(bool useGravity);
	PhysicsBody();

	void physicsUpdate(float delta) override;

	void onCollide(Collider* collider, CollisionInfo& info) override;

	// Forces are scaled by deltaTime, making acceleration consistent and even 
	void applyForce(Vector2 force);
	//void applyForce(Vector2 force, Vector2 point);

	// Impulses are not scaled by deltaTime, meaning the full force is applied in one frame
	// (Important for collisions etc)
	void applyImpulse(Vector2 impulse);
	//void applyImpulse(Vector2 impulse, std::vector<Vector2> points);
	//void applyImpulse(Vector2 impulse, Vector2 point);

	float getMass() const; float getInverseMass() const;
	float getElasticity() const;
	float getStaticFriction() const; float getKinematicFriction() const;

	Vector2 getAcceleration() const;
	Vector2 getVelocity() const override;

	void setFriction(float staticFriction, float kinematicFriction);
	void setElasticity(float newElasticity);
	void setMass(float newMass);
};

