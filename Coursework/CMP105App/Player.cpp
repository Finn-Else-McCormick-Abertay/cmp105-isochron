#include "Player.h"

Player::Player() : PhysicsBody(1, 0, 0.1, true) { }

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

	bool hasJumped = false;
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
			if (!hasJumped) { // Only allow one jump per frame
				if (downGrounded       || timeSinceDownGrounded  < coyoteTime)	{ applyForce({ 0, -jumpStrength * METRE_IN_PIXELS }); }
				else if (leftGrounded  || timeSinceLeftGrounded  < coyoteTime)	{ applyForce({ jumpStrength * METRE_IN_PIXELS,  0 }); leftGrounded = false; }
				else if (rightGrounded || timeSinceRightGrounded < coyoteTime)	{ applyForce({ -jumpStrength * METRE_IN_PIXELS, 0 }); rightGrounded = false; }
				hasJumped = true;
				// Can jump when grounded or for a few miliseconds afterwards. It just feels better that way.
				/* (especially so when jumping out of wallrunning, since you're often hitting the
					opposite directional key at the same time and that immediately ungrounds you) */
			}
			break;
		}
	}
	commandBuffer.clear();

	if (canWallRun) {
		if (leftGrounded) { applyForce({ -wallAttraction * METRE_IN_PIXELS, 0 }); }
		else if (rightGrounded) { applyForce({ wallAttraction * METRE_IN_PIXELS, 0 }); }
	}

	timeSinceDownGrounded	= downGrounded	? 0 : timeSinceDownGrounded	 + delta;
	timeSinceLeftGrounded	= leftGrounded	? 0 : timeSinceLeftGrounded	 + delta;
	timeSinceRightGrounded	= rightGrounded ? 0 : timeSinceRightGrounded + delta;
}


void Player::handleAction(Action action, bool isHeld, float actionDelta) {
	switch (action) {
	case Action::RUN_LEFT:	bufferCommand(Command::LEFT);	break;
	case Action::RUN_RIGHT:	bufferCommand(Command::RIGHT);	break;
	case Action::JUMP:		if (!isHeld) { bufferCommand(Command::JUMP); }	break;
	}
}

void Player::bufferCommand(Command command) { commandBuffer.emplace(command); }