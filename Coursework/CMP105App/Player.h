#pragma once

#include "ObjectInterfaces.h"
#include "PhysicsBody.h"
#include "SpriteContainer.h"
#include "StateInterfaces.h"
#include "PlayerStates.h"

#include "Util.h"

class Player : public PhysicsBody, public IInputListener, public StateMachine {
public:
	Player();

	void update(float delta) override;
	void handleAction(Action action, bool isHeld, float actionDelta) override;

	enum class Command { LEFT, RIGHT, JUMP };
	void bufferCommand(Command);

private:
	void specialCollisionResponse(Vector2 relativeVelocity, Vector2 normal, float impulseStrength, CollisionInfo& info) override;

	std::unordered_set<Command> commandBuffer;

	bool shouldMaintainFullMomentum = false;
	bool preJumpBuffered = false; float timeSinceJumpBuffered = 0;

	bool downGrounded = false, leftGrounded = false, rightGrounded = false;
	float timeSinceDownGrounded = 0, timeSinceLeftGrounded = 0, timeSinceRightGrounded = 0;

	Vector2 runDirection = Vector2(1, 0); Vector2 wallRunDirection = Vector2(0, 1);

	PlayerState::Context context;

	SpriteContainer playerSprite;
	RectCollisionShape playerShape = RectCollisionShape(7, 27);

	const float runAccel = 7 * METRE_IN_PIXELS; // Acceleration in ms^-2 applied when running
	const float airControlAccel = 3 * METRE_IN_PIXELS; // Acceleration in ms^-2 applied when moving while not grounded
	const float jumpStrength = 8 * METRE_IN_PIXELS; // Acceleration in ms^-2 applied when jumping

	const float coyoteTime = 0.15, jumpPreBufferTime = 0.1;
	const float wallRunThreshold = 10 * METRE_IN_PIXELS;
	const float fakeWallRunGravity = 1 * METRE_IN_PIXELS;

	const float momentumTransferThreshold = 10 * METRE_IN_PIXELS;
	const float momentumTransferCap = 13 * METRE_IN_PIXELS;
};