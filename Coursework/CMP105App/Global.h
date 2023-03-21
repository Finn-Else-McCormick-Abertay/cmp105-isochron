#pragma once

#include "Input.h"
#include "ObjectTicker.h"
#include "Framework/GameState.h"

// These must be declared here to avoid a circular dependency
class Input;
class ObjectTicker;

namespace global {
	static Input* input;
	static ObjectTicker* ticker;
	//static GameState* state;
}