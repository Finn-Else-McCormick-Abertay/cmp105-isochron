#pragma once

#include <map>

struct IState {
	struct Context { int previousState = -1, nextState = -1; };

	virtual int getNextState(Context& context) = 0;

	virtual void onUpdate(float delta, Context& context) = 0;

	virtual void onEnter(Context& context) = 0;
	virtual void onExit(Context& context) = 0;
};

class StateMachine {
	std::map<int, IState*> states;
	int currentStateId = -1;

protected:
	void createState(int, IState*);

public:
	~StateMachine();

	int getCurrentStateId();
	IState& getCurrentState();
	void setState(int, IState::Context& context);
};