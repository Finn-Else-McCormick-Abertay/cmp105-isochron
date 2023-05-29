#include "PhysicsBody.h"

PhysicsBody::PhysicsBody(float mass, float staticFriction, float kinematicFriction, float elasticity, bool useGravity) : IPhysicsObject() {
	// Set defaults
	this->useGravity = useGravity; gravityVector = DEFAULT_GRAVITY;
	this->velocity = Vector2(); this->acceleration = Vector2();
	setMass(mass); setFriction(staticFriction, kinematicFriction); setElasticity(elasticity);
}
PhysicsBody::PhysicsBody(float mass, float staticFriction, float kinematicFriction, float elasticity) : PhysicsBody(mass, staticFriction, kinematicFriction, elasticity, true) {}
PhysicsBody::PhysicsBody(float mass) : PhysicsBody(mass, 1, 0.5, 0, true) {}
PhysicsBody::PhysicsBody(bool useGravity) : PhysicsBody(1, 1, 0.5, 0, useGravity) {}
PhysicsBody::PhysicsBody() : PhysicsBody(true) {}

Vector2 PhysicsBody::calculateResultant(std::vector<Vector2> forces) const {
	//float resultantTorque = 0;
	Vector2 resultantForce;
	for (Vector2 force : forces) { resultantForce += force; /* float torque = 0; for (Vector2& point : force.points) { torque += point.cross(force.vector); } resultantTorque += torque; */ 	}
	return resultantForce;//, resultantTorque };
}

void PhysicsBody::respondToCollisions(std::unordered_map<Collider*, CollisionInfo>& collisions) {
	for (auto& pair : collisions) {
		Collider* collider = pair.first;
		try {
			PhysicsBody* body = (PhysicsBody*)collider; CollisionInfo collision = pair.second;

			Vector2 relativeVelocity = velocity - body->getVelocity();
			Vector2 edge = Vector2(-collision.normal.y, collision.normal.x);

			float velocityAlongNormal = relativeVelocity.dot(collision.normal); float velocityAlongEdge = relativeVelocity.dot(edge);

			if (velocityAlongNormal <= 0) { // If moving into the collider
				groundedVectors.push_back(-collision.normal);
				move(collision.normal * collision.depth);
				// If majorly inside the collider, move out of it, since the collison response itself won't solve that
				// (it's using formulae from the real world where objects don't clip inside each other)

				float coefficientOfRestitution = elasticity * body->getElasticity(); // This might potentially be slightly wrong (?) but right now it's fine
				float sumInverseMass = (inverseMass + body->getInverseMass());

				/*
				float angularVelocityAlongNormal = 0;
				for (Vector2& point : collisionPoints) {
					Vector2 angularVelocityAtCollisionPoint = inverseInertiaTensor * Vector2::cross(Vector2::cross(point, collision.normal), point);

					Vector2 bodyLocalCollisionPoint = body->getTransform().transformPoint(getTransform().transformPoint(point));
					Vector2 bodyAngularVelocityAtCollisionPoint = body->getInverseInertiaTensor() * Vector2::cross(Vector2::cross(bodyLocalCollisionPoint, -collision.normal), bodyLocalCollisionPoint);

					float angularVelocityAlongNormal = Vector2::dot(angularVelocityAtCollisionPoint - bodyAngularVelocityAtCollisionPoint, collision.normal);
				}
				*/

				float impulseStrength = -(1 + coefficientOfRestitution) * velocityAlongNormal / (sumInverseMass);// + angularVelocityAlongNormal);

				applyImpulse(collision.normal * impulseStrength * inverseMass);//, collision.points);

				// Not how friction coefficients work but it works for now and they literally can't be described by maths anyway
				float coefficientOfFriction = ((abs(velocityAlongEdge) < 0.1) ? staticFrictionCoefficient : kinematicFrictionCoefficient);
				float frictionIntensity = std::min(abs(velocityAlongEdge), impulseStrength * coefficientOfFriction / METRE_IN_PIXELS);
				if (velocityAlongEdge > 0) { edge *= -1.f; }
				applyImpulse(edge * (frictionIntensity));

				specialCollisionResponse(relativeVelocity,collision.normal,impulseStrength,collision);
			}
		}
		catch (int code) { debug::print("Collision between ", this, " and ", collider, " threw exception : ", code); }
		// The try/catch is to catch any potential exception from casting the collider pointer to a physics body pointer
	}
}

void PhysicsBody::specialCollisionResponse(Vector2 relativeVelocity, Vector2 normal, float impulseStrength, CollisionInfo& info) {} // This only exists to be potentially overridden

void PhysicsBody::physicsUpdate(float deltaTime) {
	groundedVectors.clear();
	if (useGravity) { applyForce(gravityVector); }

	Vector2 resultantForce = calculateResultant(thisFrameForces); thisFrameForces.clear();
	acceleration = resultantForce; velocity += acceleration * deltaTime;

	respondToCollisions(thisFrameCollisions); // Apply collision response and friction impulses
	thisFrameCollisions.clear();

	Vector2 impulseResultant = calculateResultant(thisFrameImpulses); thisFrameImpulses.clear();
	velocity += impulseResultant;

	Vector2 deltaPosition = velocity * deltaTime;
	move(deltaPosition);
}

void PhysicsBody::onCollide(Collider* collider, CollisionInfo& collision) {
	thisFrameCollisions.emplace(collider, collision);
}


//void PhysicsBody::applyForce(Vector2 force, Vector2 point) { thisFrameForces.push_back({ force,{ getInverseTransform().transformPoint(point) } }); }
void PhysicsBody::applyForce(Vector2 force) { thisFrameForces.push_back(force); /*debug::drawLine(getPosition(), getPosition() + force);*/ }

/*
void PhysicsBody::applyImpulse(Vector2 impulse, std::vector<Vector2> points) {
	std::vector<Vector2> localPoints; sf::Transform inverseTransform = getInverseTransform();
	for (Vector2& point : points) { localPoints.push_back(inverseTransform.transformPoint(point)); }
	thisFrameImpulses.push_back({ impulse, localPoints });
}
void PhysicsBody::applyImpulse(Vector2 impulse, Vector2 point) { thisFrameImpulses.push_back({ impulse,{ getInverseTransform().transformPoint(point)} }); } */
void PhysicsBody::applyImpulse(Vector2 impulse) { thisFrameImpulses.push_back(impulse); }


float	PhysicsBody::getMass() const		{ return mass; }
float	PhysicsBody::getInverseMass() const	{ return inverseMass; }
float	PhysicsBody::getElasticity() const	{ return elasticity; }

Vector2 PhysicsBody::getAcceleration() const{ return acceleration; }
Vector2 PhysicsBody::getVelocity() const	{ return velocity; }

float PhysicsBody::getStaticFriction() const { return staticFrictionCoefficient; }
float PhysicsBody::getKinematicFriction() const { return kinematicFrictionCoefficient; }
void PhysicsBody::setElasticity(float newElasticity) { elasticity = newElasticity; }

void PhysicsBody::setFriction(float staticFriction, float kinematicFriction) {
	staticFrictionCoefficient = staticFriction;
	kinematicFrictionCoefficient = kinematicFriction;
}
void PhysicsBody::setMass(float newMass) {
	mass = newMass;
	if (newMass >= INFINITY) { inverseMass = 0; }
	else { inverseMass = 1 / newMass; }
}