#include "Player.h"

Player::Player() : PhysicsBody(1, 0, 0.2, true) { }

void Player::update(float delta) {
	Collider::update(delta); // Keep ancestral collider update

	shouldMaintainFullMomentum = false;
	bool canWallRun = abs(getVelocity().magnitude()) > wallRunThreshold;

	bool downGrounded = false, leftGrounded = false, rightGrounded = false;
	for (Vector2& groundedVector : groundedVectors) {
		//debug::drawLine(getPosition(), getPosition() + groundedVector * 100.f);
		if (acos(groundedVector.dot(downVector))  < cos(M_PI / 4))	{ downGrounded  = true; }	// If difference in angle is less than 45 degrees
		if (acos(groundedVector.dot(leftVector))  < cos(M_PI / 4))	{ leftGrounded  = true; }	// (as these are both unit vectors, their dot product
		if (acos(groundedVector.dot(rightVector)) < cos(M_PI / 4))	{ rightGrounded = true; }	// is essentially the difference between their angles)
	}
	//debug::drawText(to_string("Down  : ", downGrounded, "\nLeft  : ", leftGrounded, "\nRight : ", rightGrounded), getPosition() + Vector2(-200,-100));

	for (const Command& command : commandBuffer) {
		switch (command) {
		case Command::LEFT:
			shouldMaintainFullMomentum = true;
			if (downGrounded) { applyForce({ -runAccel * METRE_IN_PIXELS, 0 }); }
			else if (leftGrounded && canWallRun) { applyForce({ 0, -runAccel * METRE_IN_PIXELS }); }
			else { applyForce({ -airControlAccel * METRE_IN_PIXELS, 0 }); }
			break;
		case Command::RIGHT:
			shouldMaintainFullMomentum = true;
			if (downGrounded) { applyForce({ runAccel * METRE_IN_PIXELS, 0 }); }
			else if (rightGrounded && canWallRun) { applyForce({ 0, -runAccel * METRE_IN_PIXELS }); }
			else { applyForce({ airControlAccel * METRE_IN_PIXELS, 0 }); }
			break;
		case Command::JUMP:
			if (downGrounded) { applyForce({ 0, -jumpStrength * METRE_IN_PIXELS }); }
			else if	(leftGrounded)	{ applyForce({ jumpStrength * METRE_IN_PIXELS,  0 }); leftGrounded = false; }
			else if (rightGrounded) { applyForce({ -jumpStrength * METRE_IN_PIXELS, 0 }); rightGrounded = false; }
			break;
		}
	}
	commandBuffer.clear();

	if (canWallRun) {
		if (leftGrounded) { applyForce({ -wallAttraction, 0 }); }
		else if (rightGrounded) { applyForce({ wallAttraction, 0 }); }
	}
}


void Player::handleAction(Action action, bool isHeld, float actionDelta) {
	switch (action) {
	case Action::RUN_LEFT:	bufferCommand(Command::LEFT);	break;
	case Action::RUN_RIGHT:	bufferCommand(Command::RIGHT);	break;
	case Action::JUMP:		if (!isHeld) { bufferCommand(Command::JUMP); }	break;
	}
}

void Player::bufferCommand(Command command) { commandBuffer.emplace(command); }