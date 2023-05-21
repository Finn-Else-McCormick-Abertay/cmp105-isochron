#pragma once

#include "ObjectInterfaces.h"
#include "PhysicsBody.h"
#include "SpriteContainer.h"

#include "Util.h"

class Player : public PhysicsBody, public IInputListener {
	const float runAccel = 8; // Acceleration in ms^-2 applied when running
	const float airControlAccel = 6; // Acceleration in ms^-2 applied when moving while not grounded
	const float jumpStrength = 9000; // Acceleration in ms^-2 applied when jumping (but only for one frame, so it has to be unreasonably high)

	const float wallAttraction = 3; // Fake gravity into wall when wallrunning

	float timeSinceDownGrounded = 0;
	float timeSinceLeftGrounded = 0;
	float timeSinceRightGrounded = 0;

	const float coyoteTime = 0.2;

	float wallRunThreshold = 10;

	const Vector2 downVector = Vector2(0, 1), leftVector = Vector2(-1, 0), rightVector = Vector2(1, 0);

public:
	enum class Command { LEFT, RIGHT, JUMP };
private:
	std::unordered_set<Command> commandBuffer;
public:

	Player();

	void update(float delta); // We are already ticked ancestrally from Collider

	void handleAction(Action action, bool isHeld, float actionDelta) override;

	void bufferCommand(Command);
};