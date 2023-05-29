#include "Player.h"

Player::Player() : PhysicsBody(5, 1, 0.6, 0, true) {
	setCollisionLayer(CollisionLayer::Player);
	setMaskLayer(CollisionLayer::Ground);
	addChild(&playerShape); playerShape.setPosition(0, 3);

	addChild(&playerSprite); playerSprite.setPosition(0, 0.5);
	playerSprite.setTexture(TextureIdentifier::playerSpritesheet);
	playerSprite.setTileDimensions(36, 32);

	createState(PlayerState::IDLE,			new PlayerState::Idle());
	createState(PlayerState::RUNNING,		new PlayerState::Running());
	createState(PlayerState::WALLRUNNING,	new PlayerState::WallRunning());
	createState(PlayerState::SLIDING,		new PlayerState::Sliding());
	createState(PlayerState::JUMPING,		new PlayerState::Jumping());
	createState(PlayerState::FALLING,		new PlayerState::Falling());
	createState(PlayerState::DIVING,		new PlayerState::Diving());

	context.playerSprite = &playerSprite;
	setState(PlayerState::IDLE, context);
}

void Player::update(float delta) {
	Collider::update(delta); // Keep ancestral collider update

	//Vector2 drawPos = global::objectManager->getActiveView().getCenter() + Vector2(-180, -100);
	//debug::drawText(to_string((int)(1/delta)), drawPos);

	Vector2 velocity = getVelocity();
	if (velocity.x < -0.1) { playerSprite.setFlipped(false); }
	else if (velocity.x > 0.1) { playerSprite.setFlipped(true); }

	shouldMaintainFullMomentum = false;
	bool canWallRun = getVelocity().magnitude() > wallRunThreshold;

	// (as these are both unit vectors, their dot product is essentially the difference between their angles)
	auto within45Degrees = [](const Vector2& testDir, const Vector2& goalDir) { return acos(testDir.dot(goalDir)) < cos(M_PI / 4); };

	downGrounded = false, leftGrounded = false, rightGrounded = false;
	for (Vector2& groundedVector : groundedVectors) {
		// Run direction changes when on a valid slope so you can run up slopes correctly
		if (within45Degrees(groundedVector, Vector2::DOWN))  { downGrounded = true;  runDirection	  = -Vector2(-groundedVector.y, groundedVector.x); }
		if (within45Degrees(groundedVector, Vector2::LEFT))  { leftGrounded = true;  wallRunDirection = -Vector2(-groundedVector.y, groundedVector.x); }
		if (within45Degrees(groundedVector, Vector2::RIGHT)) { rightGrounded = true; wallRunDirection = -Vector2(-groundedVector.y, groundedVector.x); }
	}

	// Keep into walls (so you can still jump off after you stop wall-running and start just sliding)
	if (leftGrounded) { applyForce(Vector2(-wallRunDirection.y, wallRunDirection.x) * fakeWallRunGravity); }
	if (rightGrounded) { applyForce(Vector2(-wallRunDirection.y, wallRunDirection.x) * fakeWallRunGravity); }

	// Act as grounded (both for coyote time on jumping and to negate the wobble you sometimes get from being moved totally out of a collider one frame then colliding again next frame)
	bool actAsDownGrounded  = downGrounded  || timeSinceDownGrounded  < coyoteTime;
	bool actAsLeftGrounded  = leftGrounded  || timeSinceLeftGrounded  < coyoteTime;
	bool actAsRightGrounded = rightGrounded || timeSinceRightGrounded < coyoteTime;


	context.currentVelocity = velocity;
	context.downGrounded = actAsDownGrounded;
	context.leftGrounded = actAsLeftGrounded;
	context.rightGrounded = actAsRightGrounded;

	int nextId = getCurrentState().getNextState(context);
	if (nextId != getCurrentStateId()) { setState(nextId, context); }

	getCurrentState().onUpdate(delta, context);


	if (preJumpBuffered) {
		if (timeSinceJumpBuffered <= jumpPreBufferTime) { bufferCommand(Command::JUMP); }
		else { timeSinceJumpBuffered = 0; preJumpBuffered = false; }
	}

	bool hasJumped = false;
	for (const Command& command : commandBuffer) {
		switch (command) {
		case Command::LEFT:
			shouldMaintainFullMomentum = true;
			if (actAsDownGrounded) { applyForce( -runAccel * runDirection ); }
			else if (actAsLeftGrounded && canWallRun) { applyForce( runAccel * wallRunDirection); playerSprite.setFlipped(false); }
			else { applyForce( airControlAccel * Vector2::LEFT); }
			break;
		case Command::RIGHT:
			shouldMaintainFullMomentum = true;
			if (actAsDownGrounded) { applyForce( runAccel * runDirection ); }
			else if (actAsRightGrounded && canWallRun) { applyForce( runAccel * wallRunDirection); playerSprite.setFlipped(true); }
			else { applyForce( airControlAccel * Vector2::RIGHT); }
			break;
		case Command::JUMP:
			if (!hasJumped) { // Only allow one jump per frame (commands may come in from multiple input sources)
				//setAnimation(PlayerAnimationIndex::RUN);
				if (actAsDownGrounded)		{ applyImpulse({ 0, -jumpStrength }); timeSinceJumpBuffered = 0; preJumpBuffered = false; }
				else if (actAsLeftGrounded)	{ applyImpulse({ jumpStrength,  0 }); timeSinceJumpBuffered = 0; preJumpBuffered = false; }
				else if (actAsRightGrounded){ applyImpulse({ -jumpStrength, 0 }); timeSinceJumpBuffered = 0; preJumpBuffered = false; }
				else { timeSinceJumpBuffered += delta; preJumpBuffered = true; }
				hasJumped = true;
				// Can jump when grounded or for a few miliseconds afterwards. It just feels better that way.
				/* (especially so when jumping out of wallrunning, since you're often hitting the
					opposite directional key at the same time and that immediately ungrounds you) */
			}
			break;
		}
	}
	commandBuffer.clear();

	timeSinceDownGrounded	= downGrounded	? 0 : timeSinceDownGrounded	 + delta;
	timeSinceLeftGrounded	= leftGrounded	? 0 : timeSinceLeftGrounded	 + delta;
	timeSinceRightGrounded	= rightGrounded ? 0 : timeSinceRightGrounded + delta;
}


void Player::specialCollisionResponse(Vector2 relativeVelocity, Vector2 normal, float impulseStrength, CollisionInfo& info) {
	if (info.layer != CollisionLayer::Ground) { return; }

	float transferredSpeed = abs(relativeVelocity.dot(normal));
	if (shouldMaintainFullMomentum && transferredSpeed > momentumTransferThreshold) {
		transferredSpeed = (transferredSpeed > momentumTransferCap) ? momentumTransferCap : transferredSpeed;

		Vector2 edge = Vector2(-normal.y, normal.x);
		Vector2 pretendAccel = getAcceleration(); pretendAccel.y *= -1; // Go in the direction of motion when landing on ground, but the reverse on walls
		if (pretendAccel.dot(edge) < 0) { edge = -edge; };

		applyImpulse(edge * transferredSpeed);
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