#pragma once

#include "ObjectInterfaces.h"
#include "PolygonContainer.h"
#include "NineRectContainer.h"
#include "BitmapTextContainer.h"
#include "Button.h"

#include "Debug.h"

#include <unordered_set>
#include <vector>

class MenuWindow;

class WindowOwner {
public:
	virtual void returnFrom(MenuWindow* window) = 0;
};

class MenuWindow : public TreeNode, public IInputListener, public ButtonCallbackReciever {
	WindowOwner* owner;

	PolygonContainer* gradient;
	NineRectContainer* nineRect;
	BitmapTextContainer* titleText;

	std::vector<std::pair<Button*,std::string>> buttons;
	bool horizontalButtons;
	int selectedButtonIndex;

	bool active;

public:
	MenuWindow(WindowOwner* owner, int renderDepth = 0, int backgroundDepth = 5, float width = 20, float height = 20, std::string title = "", std::vector<std::string> buttonNames = {}, float buttonWidth = 20, float buttonHeight = 10, float buttonGap = 1, bool horizontalButtons = false);
	~MenuWindow();

	void handleAction(Action action, bool isHeld, float actionDelta) override;

	virtual void onButtonPressed(std::string buttonIdentifier) = 0;
	virtual void onClose();

	bool isActive();
	void setActive(bool);
};