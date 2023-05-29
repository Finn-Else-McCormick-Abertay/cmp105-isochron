#pragma once

#include "Vector2.h"
#include <bitset>

constexpr const int METRE_IN_PIXELS = 16;
const Vector2 DEFAULT_GRAVITY = Vector2(0.0f, 9.8f * METRE_IN_PIXELS);

enum class CollisionLayer { Default = 0, Ground = 1, Enemy = 2, Player = 3, Interactable = 4 };
constexpr const int MAX_COLLISION_LAYER = 4;
using LayerFlags = std::bitset<MAX_COLLISION_LAYER + 1>;
static std::string layerStrings[MAX_COLLISION_LAYER + 1] = { "Default", "Ground", "Enemy", "Player", "Interactable" };

constexpr const int MAX_RENDER_LAYER = 255;