#pragma once

#include "Vector2.h"

constexpr const int METRE_IN_PIXELS = 15;
const Vector2 DEFAULT_GRAVITY = Vector2(0, 9.8 * METRE_IN_PIXELS);

enum class CollisionLayer { NoCollision = 0, Ground = 1, Enemy = 2, Player = 3, Interactable = 4 };
constexpr const int MIN_COLLISION_LAYER = 0, MAX_COLLISION_LAYER = 4;

constexpr const int MIN_RENDER_LAYER = 0, MAX_RENDER_LAYER = 255;