#pragma once

#include "StateInterfaces.h"
#include "SpriteContainer.h"

#include "Vector2.h"
#include "Constants.h"

namespace PlayerState {

	enum Id { NONE = -1, IDLE, RUNNING, WALLRUNNING, SLIDING, JUMPING, DIVING, FALLING };

	struct Context : IState::Context {
		Vector2 currentVelocity; bool downGrounded = false, leftGrounded = false, rightGrounded = false;
		SpriteContainer* playerSprite;
	};

	enum class PlayerAnimationId { IDLE, RUN, FALL, JUMP };
	const std::unordered_map<PlayerAnimationId, Animation::Data> PLAYER_ANIMATIONS{
		{ PlayerAnimationId::IDLE, Animation::Data(0,1) },
		{ PlayerAnimationId::RUN, Animation::Data(1,4,0.2,true) },
		{ PlayerAnimationId::FALL, Animation::Data(2,1) },
		{ PlayerAnimationId::JUMP, Animation::Data(3,1) }
	};


	struct Idle : IState {
		int getNextState(Context& context) override;

		void onUpdate(float delta, Context& context) override;

		void onEnter(Context& context) override;
		void onExit(Context& context) override;
	};

	struct Running : IState {
		int getNextState(Context& context) override;

		void onUpdate(float delta, Context& context) override;

		void onEnter(Context& context) override;
		void onExit(Context& context) override;
	};

	struct WallRunning : IState {
		int getNextState(Context& context) override;

		void onUpdate(float delta, Context& context) override;

		void onEnter(Context& context) override;
		void onExit(Context& context) override;
	};

	struct Sliding : IState {
		int getNextState(Context& context) override;

		void onUpdate(float delta, Context& context) override;

		void onEnter(Context& context) override;
		void onExit(Context& context) override;
	};

	struct Jumping : IState {
		int getNextState(Context& context) override;

		void onUpdate(float delta, Context& context) override;

		void onEnter(Context& context) override;
		void onExit(Context& context) override;
	};

	struct Diving : IState {
		int getNextState(Context& context) override;

		void onUpdate(float delta, Context& context) override;

		void onEnter(Context& context) override;
		void onExit(Context& context) override;
	};

	struct Falling : IState {
		int getNextState(Context& context) override;

		void onUpdate(float delta, Context& context) override;

		void onEnter(Context& context) override;
		void onExit(Context& context) override;
	};
}