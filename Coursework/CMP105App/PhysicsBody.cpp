#include "PhysicsBody.h"

PhysicsBody::PhysicsBody(float mass, float elasticity, float roughness, bool useGravity) : IPhysicsObject() {
	// Set defaults
	physicsPaused = false;
	this->useGravity = useGravity; gravityVector = DEFAULT_GRAVITY;
	setMass(mass);
	this->velocity = Vector2();
	this->elasticity = elasticity;
	this->roughness = roughness;
}
PhysicsBody::PhysicsBody(float mass, float elasticity, float roughness) : PhysicsBody(mass, elasticity, roughness, true) {}
PhysicsBody::PhysicsBody(float mass) : PhysicsBody(mass, 0, 1, true) {}
PhysicsBody::PhysicsBody(bool useGravity) : PhysicsBody(1, 0, 1, useGravity) {}
PhysicsBody::PhysicsBody() : PhysicsBody(true) {}


// Apply force for this frame
void PhysicsBody::applyForce(Vector2 force, Vector2 point) {
	Vector2 relativePoint = point - TreeNode::getPosition(); // Point of application relative to origin
	thisFrameForces.push_back({ force,relativePoint });
}
void PhysicsBody::applyForce(Vector2 force) { thisFrameForces.push_back({ force, Vector2() }); }

Vector2 PhysicsBody::calculateResultant(std::vector<Force> forces) const {
	//double resultantTorque = 0;
	Vector2 resultantForce;
	for (Force force : forces) {
		Vector2 forceVector = force.vector;
		Vector2 relativePoint = force.point;

		//double angle = force.angleTo(relativePoint);
		//double distance = relativePoint.magnitude();
		//double mag = force.magnitude();

		//double forcePerpendicular = sin(angle)*mag;
		//double forceParallel = cos(angle)*mag;

		//resultantTorque += forcePerpendicular * distance;//??

		//double globalAngle = Vector2(0, 1).angleTo(relativePoint);
		//resultantForce += Vector2(0,forceParallel).rotatedBy(globalAngle);

		resultantForce += forceVector;
	}
	return resultantForce;
}

void PhysicsBody::physicsUpdate(float deltaTime) {
	if (!physicsPaused) {
		groundedVectors.clear();

		if (useGravity) { applyForce(gravityVector); }

		Vector2 resultantForce = calculateResultant(thisFrameForces);

		Vector2 acceleration = resultantForce * inverseMass;
		velocity += acceleration * deltaTime;

		std::vector<Force> collisionForces = {};
		Vector2 resultantFriction;
		for (const std::pair<Collider*, Vector2>& pair : getThisFrameCollisions()) {
			Collider* collider = pair.first;
			try {
				/* Momentum is technically being lost in this operation, but, as long as the other collider is also trying to collide with this
				   one, it will balance itself out and momentum will be conserved. It doesn't matter when colliding with the infinite-mass walls. */

				PhysicsBody* body = (PhysicsBody*)collider; Vector2 normal = pair.second;
				Vector2 relativeVelocity = velocity - body->getVelocity();
				Vector2 dir = normal.normalised(); Vector2 edge = Vector2(-dir.y, dir.x).normalised();
				float velocityAlongNormal = relativeVelocity.dot(dir); float velocityAlongEdge = relativeVelocity.dot(edge);

				if (velocityAlongNormal < 0) { // If moving into the collider
					groundedVectors.push_back(-dir);

					float coefficientOfRestitution = elasticity * body->getElasticity(); // This might potentially be slightly wrong (?) but right now it's fine
					float sumInverseMass = (inverseMass + body->getInverseMass());

					float impulseStrength = -(1 + coefficientOfRestitution) * velocityAlongNormal / sumInverseMass;
					collisionForces.push_back({ dir * impulseStrength, Vector2() });
					if (shouldMaintainFullMomentum && velocity.magnitude() > momentumTransferThreshold) {
						Vector2 accelerationDirection = acceleration.normalised();
						accelerationDirection.y *= -1;
						float dottedAcceleration = accelerationDirection.dot(edge);
						float multiplier = (dottedAcceleration > 0 ? 1.f : -1.f);
						collisionForces.push_back({ edge * (-velocityAlongNormal - std::min(impulseStrength,momentumTransferThreshold)) * multiplier, Vector2()});
					}

					if (velocityAlongEdge > 0) { edge = -edge; }
					velocityAlongEdge = std::abs(velocityAlongEdge);
					float coefficientOfFriction = roughness * body->getRoughness(); // This is physically nonsense but a workable approximation for now
					Vector2 friction = edge * std::min(velocityAlongEdge, impulseStrength * coefficientOfFriction) / sumInverseMass;

					resultantFriction += friction;
				}
			}
			catch (int code) { debug::print("Collision between ", this, " and ", collider, " threw exception : ", code); }
			// The try/catch is to catch any potential exception from casting the collider pointer to a physics body pointer
		}

		// The force from collisions is calculated seperately because it can't be scaled by delta time
		// (since the collision needs to fully resolve during this frame)
		Vector2 collisionResultantForce = calculateResultant(collisionForces);

		velocity += collisionResultantForce * inverseMass; // Collision response not delta scaled
		velocity += resultantFriction;

		Vector2 deltaPosition = velocity * deltaTime;

		//angularVelocity += resultantTorque * deltaTime;
		//double torque = relativePoint.cross(force);

		TreeNode::move(deltaPosition);

		//debug::drawText(debug::asString(velocity), getPosition() + Vector2(0, 10));
	}

	thisFrameForces.clear();
}

float PhysicsBody::getMass() const { return mass; }
float PhysicsBody::getInverseMass() const { return inverseMass; }
float PhysicsBody::getElasticity() const { return elasticity; }
float PhysicsBody::getRoughness() const { return roughness; }
Vector2 PhysicsBody::getVelocity() const { return velocity; }
//double DynamicBody::getAngularVelocity() { return angularVelocity; }

void PhysicsBody::setMass(float newMass) {
	mass = newMass;
	if (newMass >= INFINITY) { inverseMass = 0; }
	else { inverseMass = 1 / newMass; }
}
//void DynamicBody::setAngularMass(double newAngularMass) { if (newAngularMass != 0) { angularMass = newAngularMass; } }