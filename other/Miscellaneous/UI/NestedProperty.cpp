#include "UI/NestedProperty.hpp"



UI::NestedProperty::NestedProperty(const char * name)
	: UI::Control_::GroupBox()
	, Toggle()
{
	StackYType = EStackType::Min;
	SizeLimitYType = ESizeLimitType::Both;

	//Toggle.AnchorXTypeBoth(0, 0);
	Toggle.Make_Anchor_X_Both(nullptr, nullptr);
	Toggle.SetText(name);
	Toggle.ClickFunc.Assign(this, &NestedProperty::ToggleFunc);
	ChildInsert(Toggle);
}



void UI::NestedProperty::Maximize()
{
	for (unsigned int i = 0; i < Children.Count(); i++)
	{
		if (Children[i] != &Toggle)
		{
			Children[i] -> Show();
		}
	}
	Expanded = true;
	ExpansionChanged();
}
void UI::NestedProperty::Minimize()
{
	for (unsigned int i = 0; i < Children.Count(); i++)
	{
		if (Children[i] != &Toggle)
		{
			Children[i] -> Hide();
		}
	}
	Expanded = false;
	ExpansionChanged();
}
void UI::NestedProperty::ExpansionChanged()
{
	StackUpdate(); // try to get rid of this. this should be done internally
	SizeLimitUpdate();

	NestedProperty * control = dynamic_cast<NestedProperty *>(Parent());
	if (control != nullptr)
	{
		control -> ExpansionChanged();
	}
}

#include "User/Args/_Include.hpp"
#include "User/Haptic/Action.hpp"
void UI::NestedProperty::ToggleFunc(MouseButtonArgs args)
{
	if (args.Action == HapticAction::Press)
	{
		if (Expanded)
		{
			Minimize();
		}
		else
		{
			Maximize();
		}
	}
}
