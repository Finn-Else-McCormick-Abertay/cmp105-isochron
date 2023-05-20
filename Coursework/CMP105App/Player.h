#pragma once

#include "ObjectInterfaces.h"
#include "PhysicsBody.h"
#include "SpriteContainer.h"

#include "Util.h"

class Player : public PhysicsBody, public IInputListener {
	float runAccel = 8; // Acceleration in ms^-2 applied when running
	float airControlAccel = 5; // Acceleration in ms^-2 applied when moving while not grounded
	float wallAttraction = 3; // Fake gravity into wall when wallrunning
	float jumpStrength = 5000; // Acceleration in ms^-2 applied when jumping (but only for one frame, so it has to be unreasonably high)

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