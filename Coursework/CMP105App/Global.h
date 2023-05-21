#pragma once

#include "Input.h"
#include "ObjectManager.h"
#include "ResourceManager.h"
#include "GameState.h"

// These must be declared here to avoid a cyclical dependency
class Input;
class ObjectManager;
class ResourceManager;

namespace global {
	extern Input* input;
	extern ObjectManager* objectManager;
	extern GameState* state;
	extern ResourceManager* resourceManager;
}