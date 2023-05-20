#pragma once

#include <bitset>

enum class PauseFlag { UPDATE = 0, PHYSICS = 1, UI = 2, RENDER = 3 };
using PauseFlags = std::bitset<4>;

class GameState {
	PauseFlags pause;

public:
	bool testPauseFlag(PauseFlag flag) const;

	void setPauseFlag(PauseFlag flag);
	void clearPauseFlag(PauseFlag flag);

	void pauseAll();
	void unpauseAll();
};

