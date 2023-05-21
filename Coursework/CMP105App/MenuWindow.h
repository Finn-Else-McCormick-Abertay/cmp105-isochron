#pragma once

#include "ObjectInterfaces.h"
#include "PolygonContainer.h"
#include "NineRectContainer.h"
#include "BitmapTextContainer.h"
#include "Button.h"

#include "Debug.h"

#include <vector>

class MenuWindow : public TreeNode, public ButtonCallbackReciever {
	PolygonContainer* gradient;
	NineRectContainer* nineRect;
	BitmapTextContainer* titleText;

	std::vector<std::string> buttonNames;
	std::vector<Button*> buttons;

public:
	MenuWindow(float width = 20, float height = 20, std::string title = "", std::vector<std::string> buttonNames = {}, float buttonWidth = 20, float buttonHeight = 10, float buttonGap = 1);
	~MenuWindow();

	virtual void onButtonPressed(std::string buttonIdentifier);
};