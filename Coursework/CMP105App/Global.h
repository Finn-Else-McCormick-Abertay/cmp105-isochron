#pragma once

#include "Input.h"
#include "ObjectManager.h"
#include "Framework/GameState.h"

// These must be declared here to avoid a cyclical dependency
class Input;
class ObjectManager;

namespace global {
	extern Input* input;
	extern ObjectManager* objectManager;
	//static GameState* state;
}