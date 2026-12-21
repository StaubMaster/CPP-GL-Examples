#include "Test/Selector.hpp"
#include "ContextBase.hpp"



TestSelector::TestSelector()
	: UI::Control_::Form()
	, TitleText()
	, QuitButton()
	, ReButton()
	, TileGridButton()
	, TextButton()
	, GraphButton()
	, TestScrollButton()
	, TestListButton()
	, DirectoryNavigatorButton()
{
	TitleText.Make_Anchor_X_Both(nullptr, nullptr);
	TitleText.Make_Anchor_Y_Min(nullptr);
	TitleText.SetText("User Interface Tests");

	QuitButton.Make_Anchor_X_Both(nullptr, nullptr);
	QuitButton.Make_Anchor_Y_Min(&TitleText);
	QuitButton.SetText("Quit");
	QuitButton.ClickFunc.Assign(this, &TestSelector::QuitFunc);

	ReButton.Make_Anchor_X_Both(nullptr, nullptr);
	ReButton.Make_Anchor_Y_Min(&QuitButton);
	ReButton.SetText("Re");
	ReButton.ClickFunc.Assign(this, &TestSelector::ReFunc);

	ChildInsert(TitleText);
	ChildInsert(QuitButton);
	ChildInsert(ReButton);



	TileGridButton.Make_Anchor_X_Both(nullptr, nullptr);
	TileGridButton.Make_Anchor_Y_Min(&ReButton);
	TileGridButton.SetText("TileGrid");

	TextButton.Make_Anchor_X_Both(nullptr, nullptr);
	TextButton.Make_Anchor_Y_Min(&TileGridButton);
	TextButton.SetText("Text");

	GraphButton.Make_Anchor_X_Both(nullptr, nullptr);
	GraphButton.Make_Anchor_Y_Min(&TextButton);
	GraphButton.SetText("Graph");

	TestScrollButton.Make_Anchor_X_Both(nullptr, nullptr);
	TestScrollButton.Make_Anchor_Y_Min(&GraphButton);
	TestScrollButton.SetText("TestScroll");

	TestListButton.Make_Anchor_X_Both(nullptr, nullptr);
	TestListButton.Make_Anchor_Y_Min(&TestScrollButton);
	TestListButton.SetText("TestList");

	DirectoryNavigatorButton.Make_Anchor_X_Both(nullptr, nullptr);
	DirectoryNavigatorButton.Make_Anchor_Y_Min(&TestListButton);
	DirectoryNavigatorButton.SetText("DirectoryNavigator");

	ChildInsert(TileGridButton);
	ChildInsert(TextButton);
	ChildInsert(GraphButton);
	ChildInsert(TestScrollButton);
	ChildInsert(TestListButton);
	ChildInsert(DirectoryNavigatorButton);

	StackYType = EStackType::StackMin;
}

#include "new.hpp"

void TestSelector::QuitFunc(MouseButtonArgs args)
{
	if (args.Action == Action::Press)
	{
		ContextBase::Quit();
	}
}
void TestSelector::ReFunc(MouseButtonArgs args)
{
	if (args.Action == Action::Press)
	{
		ContextBase::Change(newUserInterfaceContext);
	}
}
