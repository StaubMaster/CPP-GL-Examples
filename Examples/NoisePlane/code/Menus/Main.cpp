#include "Main.hpp"



MainMenu::~MainMenu() { }
MainMenu::MainMenu()
	: UI::Control::Form()
{
	MakeTransparent();

	float y;
	y = 0.0f;

	ButtonPlay.AnchorXTypeMin(0);
	ButtonPlay.AnchorYTypeMin(y);
	ChildInsert(ButtonPlay);

	y = ButtonPlay.Anchor.Y.GetMinSize();

	ButtonTerminate.AnchorXTypeMin(0);
	ButtonTerminate.AnchorYTypeMin(y);
	ChildInsert(ButtonTerminate);
}
