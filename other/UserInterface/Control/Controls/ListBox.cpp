#include "Control/Controls/ListBox.hpp"
//#include "AnchorEnum.hpp"



ColorF4 UI::Control_::ListBox::Item::Color() const
{
	if (IsHovering())
	{
		return ColorHover;
	}
	else
	{
		return ColorDefault;
	}
}



UI::Control_::ListBox::Item::Item(UI::Control_::ListBox & listBox, unsigned int idx, const char * name, void * obj)
	: BaseText()
	, ListBox_(listBox)
	, Index(idx)
	, Object(obj)
{
	AnchorXType = EAnchorType::Min;
	AnchorYType = EAnchorType::Min;
	AnchorSize = VectorF2(75, 16);



//	ColorDefault = ColorF4(0.125f * 5, 0.125f * 5, 0.125f * 5);
//	ColorHover   = ColorF4(0.125f * 4, 0.125f * 4, 0.125f * 4);

	ColorDefault = ColorF4(0.125f * 6, 0.125f * 6, 0.125f * 6);
	ColorHover   = ColorF4(0.125f * 5, 0.125f * 5, 0.125f * 5);
//	ColorHover   = ColorF4(0.125f * 4, 0.125f * 4, 0.125f * 8);



//	DistMargin = BoxF2(VectorF2(0.0f), VectorF2(0.0f));
	//AnchorXTypeMarginBoth(0, 0);
	Make_Anchor_X_Both(nullptr, nullptr); // ?

	SetText(name);
}



#include "User/Args/_Include.hpp"
#include "HoverArgs.hpp"
#include "User/Haptic/Action.hpp"
void UI::Control_::ListBox::Item::RelayClick(MouseButtonArgs args)
{
	ListBox_.ItemClickFunc(args, *this);
}





UI::Control_::ListBox::~ListBox()
{
	for (unsigned int i = 0; i < Items.Count(); i++)
	{
		delete Items[i];
	}
}
UI::Control_::ListBox::ListBox()
	: UI::Control_::ScrollBox()
{ }



void UI::Control_::ListBox::ItemsClear()
{
	ChildClear();
	for (unsigned int i = 0; i < Items.Count(); i++)
	{
		delete Items[i];
	}
	Items.Clear();
	ClickedObject = nullptr;
}
void UI::Control_::ListBox::ItemNew(const char * name, void * obj)
{
	Item * item = new Item(*this, Items.Count(), name, obj);
	Items.Insert(item);
	ChildInsert(*item);
}



void UI::Control_::ListBox::ItemClickFunc(MouseButtonArgs args, const Item & item)
{
	if (args.Action == HapticAction::Press)
	{
		ClickedObject = item.Object;
		ItemFunc.TryInvoke(item);
	}
}
