#include "PlayerStates.h"

int PlayerState::Idle::getNextState(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	if (!ctx.downGrounded && !ctx.leftGrounded && !ctx.rightGrounded) { return FALLING; }

	if (ctx.downGrounded && (abs(ctx.currentVelocity.x) > 1 * METRE_IN_PIXELS)) { return RUNNING; }
	if ((ctx.leftGrounded || ctx.rightGrounded) && ctx.currentVelocity.y < 0) { return WALLRUNNING; }

	return IDLE;
}
void PlayerState::Idle::onUpdate(float delta, Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

}
void PlayerState::Idle::onEnter(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	ctx.playerSprite->setAnimation(PLAYER_ANIMATIONS.at(PlayerAnimationId::IDLE),false);
}
void PlayerState::Idle::onExit(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

}


int PlayerState::Running::getNextState(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	if (!ctx.downGrounded && !ctx.leftGrounded && !ctx.rightGrounded) { return FALLING; }

	if (ctx.downGrounded && (abs(ctx.currentVelocity.x) < 1 * METRE_IN_PIXELS)) { return IDLE; }
	if ((ctx.leftGrounded || ctx.rightGrounded) && ctx.currentVelocity.y < 0) { return WALLRUNNING; }

	return RUNNING;
}
void PlayerState::Running::onUpdate(float delta, Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	float horizontalSpeed = abs(ctx.currentVelocity.x);
	float scaledSpeed = std::min(horizontalSpeed / METRE_IN_PIXELS / 6, 2.7f);
	debug::print(scaledSpeed);

	ctx.playerSprite->getAnimation()->setSpeed(scaledSpeed);
}
void PlayerState::Running::onEnter(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	ctx.playerSprite->setAnimation(PLAYER_ANIMATIONS.at(PlayerAnimationId::RUN), true);
}
void PlayerState::Running::onExit(Context& context) {
}


int PlayerState::WallRunning::getNextState(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	if (!ctx.downGrounded && !ctx.leftGrounded && !ctx.rightGrounded) { return FALLING; }

	if (ctx.downGrounded) {
		if (abs(ctx.currentVelocity.x) > 1 * METRE_IN_PIXELS) { return RUNNING; }
		return IDLE;
	}

	return WALLRUNNING;
}
void PlayerState::WallRunning::onUpdate(float delta, Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

}
void PlayerState::WallRunning::onEnter(Context& context) {

}
void PlayerState::WallRunning::onExit(Context& context) {

}


int PlayerState::Sliding::getNextState(Context& context) {
	return SLIDING;
}
void PlayerState::Sliding::onUpdate(float delta, Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

}
void PlayerState::Sliding::onEnter(Context& context) {

}
void PlayerState::Sliding::onExit(Context& context) {

}


int PlayerState::Jumping::getNextState(Context& context) {
	return JUMPING;
}
void PlayerState::Jumping::onUpdate(float delta, Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

}
void PlayerState::Jumping::onEnter(Context& context) {

}
void PlayerState::Jumping::onExit(Context& context) {

}


int PlayerState::Diving::getNextState(Context& context) {
	return DIVING;
}
void PlayerState::Diving::onUpdate(float delta, Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

}
void PlayerState::Diving::onEnter(Context& context) {

}
void PlayerState::Diving::onExit(Context& context) {

}


int PlayerState::Falling::getNextState(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	if (ctx.downGrounded) {
		if (abs(ctx.currentVelocity.x) > 1 * METRE_IN_PIXELS) { return RUNNING; }
		return IDLE;
	}

	if (ctx.leftGrounded || ctx.rightGrounded) { return WALLRUNNING; }

	return FALLING;
}
void PlayerState::Falling::onUpdate(float delta, Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

}
void PlayerState::Falling::onEnter(Context& tempCtx) {
	PlayerState::Context& ctx = (PlayerState::Context&)tempCtx;

	ctx.playerSprite->setAnimation(PLAYER_ANIMATIONS.at(PlayerAnimationId::FALL), false);
}
void PlayerState::Falling::onExit(Context& context) {

}