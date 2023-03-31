#pragma once

#include "Input.h"
#include "Manager.h"
#include "Framework/GameState.h"

// These must be declared here to avoid a cyclical dependency
class Input;
class Manager;

namespace global {
	static Input* input;
	static Manager* manager;
	//static GameState* state;
}