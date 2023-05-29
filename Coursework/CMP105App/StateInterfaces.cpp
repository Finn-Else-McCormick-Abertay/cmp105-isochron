#include "StateInterfaces.h"

void StateMachine::createState(int id, IState* statePtr) {
	if (states.contains(id) && states.at(id) != nullptr) { delete states.at(id); }
	states[id] = statePtr;
}

StateMachine::~StateMachine() {
	for (auto& pair : states) { if (pair.second != nullptr) { delete pair.second; } }
}

int StateMachine::getCurrentStateId() { return currentStateId; }

IState& StateMachine::getCurrentState() { return *states.at(currentStateId); }

void StateMachine::setState(int newId, IState::Context& ctx) {
	if (newId == -1 || newId == currentStateId) { return; }

	ctx.nextState = newId; if (currentStateId != -1) { getCurrentState().onExit(ctx); }

	ctx.nextState = -1; ctx.previousState = currentStateId;
	currentStateId = newId; getCurrentState().onEnter(ctx);
}