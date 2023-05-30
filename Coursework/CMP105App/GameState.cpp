#include "GameState.h"

bool GameState::testPauseFlag(PauseFlag flag) const { return pause.test((int)flag); }

void GameState::setPauseFlag(PauseFlag flag) { pause.set((int)flag); };
void GameState::clearPauseFlag(PauseFlag flag) { pause.reset((int)flag); };

void GameState::pauseAll() { pause = 0B1111; }
void GameState::unpauseAll() { pause = 0B0000; }


bool GameState::isInGame() const { return inGame; }
void GameState::setInGame(bool newInGame) { inGame = newInGame; }