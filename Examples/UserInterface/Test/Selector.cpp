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
	//float y = 0.0f;

	//TitleText.AnchorXTypeMarginBoth(0, 0);
	//y = TitleText.AnchorYTypeMarginMin(y);
	TitleText.Make_Anchor_X_Both(nullptr, nullptr);
	TitleText.Make_Anchor_Y_Min(nullptr);
	TitleText.SetText("User Interface Tests");

	//QuitButton.AnchorXTypeMarginBoth(0, 0);
	//y = QuitButton.AnchorYTypeMarginMin(y);
	QuitButton.Make_Anchor_X_Both(nullptr, nullptr);
	QuitButton.Make_Anchor_Y_Min(&TitleText);
	QuitButton.SetText("Quit");
	QuitButton.ClickFunc.Assign(this, &TestSelector::QuitFunc);

	//ReButton.AnchorXTypeMarginBoth(0, 0);
	//y = ReButton.AnchorYTypeMarginMin(y);
	ReButton.Make_Anchor_X_Both(nullptr, nullptr);
	ReButton.Make_Anchor_Y_Min(&QuitButton);
	ReButton.SetText("Re");
	ReButton.ClickFunc.Assign(this, &TestSelector::ReFunc);

	ChildInsert(TitleText);
	ChildInsert(QuitButton);
	ChildInsert(ReButton);



	//TileGridButton.AnchorXTypeMarginBoth(0, 0);
	//y = TileGridButton.AnchorYTypeMarginMin(y);
	TileGridButton.Make_Anchor_X_Both(nullptr, nullptr);
	TileGridButton.Make_Anchor_Y_Min(&ReButton);
	TileGridButton.SetText("TileGrid");

	//TextButton.AnchorXTypeMarginBoth(0, 0);
	//y = TextButton.AnchorYTypeMarginMin(y);
	TextButton.Make_Anchor_X_Both(nullptr, nullptr);
	TextButton.Make_Anchor_Y_Min(&TileGridButton);
	TextButton.SetText("Text");

	//GraphButton.AnchorXTypeMarginBoth(0, 0);
	//y = GraphButton.AnchorYTypeMarginMin(y);
	GraphButton.Make_Anchor_X_Both(nullptr, nullptr);
	GraphButton.Make_Anchor_Y_Min(&TextButton);
	GraphButton.SetText("Graph");

	//TestScrollButton.AnchorXTypeMarginBoth(0, 0);
	//y = TestScrollButton.AnchorYTypeMarginMin(y);
	TestScrollButton.Make_Anchor_X_Both(nullptr, nullptr);
	TestScrollButton.Make_Anchor_Y_Min(&GraphButton);
	TestScrollButton.SetText("TestScroll");

	//TestListButton.AnchorXTypeMarginBoth(0, 0);
	//y = TestListButton.AnchorYTypeMarginMin(y);
	TestListButton.Make_Anchor_X_Both(nullptr, nullptr);
	TestListButton.Make_Anchor_Y_Min(&TestScrollButton);
	TestListButton.SetText("TestList");

	//DirectoryNavigatorButton.AnchorXTypeMarginBoth(0, 0);
	//y = DirectoryNavigatorButton.AnchorYTypeMarginMin(y);
	DirectoryNavigatorButton.Make_Anchor_X_Both(nullptr, nullptr);
	DirectoryNavigatorButton.Make_Anchor_Y_Min(&TestListButton);
	DirectoryNavigatorButton.SetText("DirectoryNavigator");

	ChildInsert(TileGridButton);
	ChildInsert(TextButton);
	ChildInsert(GraphButton);
	ChildInsert(TestScrollButton);
	ChildInsert(TestListButton);
	ChildInsert(DirectoryNavigatorButton);

	//StackYType = EStackType::StackMinFit;
	StackYType = EStackType::StackMin;
}

#include "new.hpp"

void TestSelector::QuitFunc(ClickArgs args)
{
	if (args.Action == Action::Press)
	{
		ContextBase::Quit();
	}
}
void TestSelector::ReFunc(ClickArgs args)
{
	if (args.Action == Action::Press)
	{
		ContextBase::Change(newUserInterfaceContext);
	}
}
