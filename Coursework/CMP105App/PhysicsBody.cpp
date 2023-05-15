#include "PhysicsBody.h"

PhysicsBody::PhysicsBody(double mass, bool useGravity) : IPhysicsObject() {
	// Set defaults
	physicsPaused = false;
	this->useGravity = useGravity;
	this->mass = mass;
	//this->angularMass = angularMass;
	this->velocity = Vector2();
	//this->angularVelocity = 0;
}
PhysicsBody::PhysicsBody(double mass) : PhysicsBody(mass, true) {}
PhysicsBody::PhysicsBody(bool useGravity) : PhysicsBody(1, useGravity) {}
PhysicsBody::PhysicsBody() : PhysicsBody(1,true) {}


// Apply force for this frame
void PhysicsBody::applyForce(Vector2 force, Vector2 point) {
	Vector2 relativePoint = point - TreeNode::getPosition(); // Point of application relative to origin
	thisFrameForces.push_back({ force,relativePoint });
}
void PhysicsBody::applyForce(Vector2 force) {
	thisFrameForces.push_back({force,Vector2(0,0)});
}

void PhysicsBody::physicsUpdate(float deltaTime) {
	if (physicsPaused) { return; }

	if (useGravity) { applyForce(DEFAULT_GRAVITY);	}

	//double resultantTorque = 0;
	Vector2 resultantForce;
	for (auto& pair : thisFrameForces) {
		Vector2 force = pair.first;
		//Vector2 relativePoint = pair.second;

		//double angle = force.angleTo(relativePoint);
		//double distance = relativePoint.magnitude();//??
		//double mag = force.magnitude();
		
		//double forcePerpendicular = sin(angle)*mag;
		//double forceParallel = cos(angle)*mag;

		//resultantTorque += forcePerpendicular * distance;//??

		//double globalAngle = Vector2(0, 1).angleTo(relativePoint);
		//resultantForce += Vector2(0,forceParallel).rotatedBy(globalAngle);

		resultantForce += force;
	}

	//Vector2 acceleration = Vector2(resultantForce.x / mass, resultantForce.y / mass);
	Vector2 acceleration = Vector2(resultantForce.x, resultantForce.y);
	velocity += acceleration * deltaTime;
	Vector2 deltaPosition = velocity * deltaTime;

	//std::cout << velocity.x << " " << velocity.y << std::endl;

	//angularVelocity += resultantTorque * deltaTime;

	//double torque = relativePoint.cross(force);

	TreeNode::move(deltaPosition);

	thisFrameForces.clear();
}

void PhysicsBody::onCollide(Collider* collider, CollisionLayer layer) {

}

double PhysicsBody::getMass() { return mass; }
Vector2 PhysicsBody::getVelocity() { return velocity; }
//double DynamicBody::getAngularVelocity() { return angularVelocity; }

void PhysicsBody::setMass(double newMass) { if (newMass != 0) { mass = newMass; } }
//void DynamicBody::setAngularMass(double newAngularMass) { if (newAngularMass != 0) { angularMass = newAngularMass; } }