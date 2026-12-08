#include "Control/Controls/ScrollBox.hpp"
#include "ValueType/Box/F1.hpp"

// Debug
#include <iostream>
#include <ValueType/_Show.hpp>



UI::Control_::ScrollContent::ScrollContent(ScrollBox & box)
	: Control()
	, Box(box)
{ }

void UI::Control_::ScrollContent::BoxChanged()
{
	Control::BoxChanged();
	Box.ScrollCalc();
}



UI::Control_::ScrollBox::ScrollBox()
	: Control()
	, Content(*this)
	, ScrollBar()
{
	ColorDefault = ColorF4(0.75f, 0.75f, 0.75f);

	Content.ColorDefault = ColorF4(0.75f, 0.75f, 0.75f);

	//ScrollBar.AnchorXTypeMarginMax(0, 10);
	//ScrollBar.AnchorYTypeMarginBoth(0, 0);
	ScrollBar.Make_Anchor_X_Max(nullptr, 10);
	ScrollBar.Make_Anchor_Y_Both(nullptr, nullptr);
	ScrollBar.ValueRange.Min.Y = 0.0f;
	ScrollBar.ValueRange.Max.Y = 1.0f;
	ScrollBar.NubSize.X = 10.0f;
	ScrollBar.NubSize.Y = 100.0f;
	ScrollBar.ValueYChangedFunc.Assign(this, &ScrollBox::ScrollFunc);

	//Content.AnchorXTypeMarginBoth(0, ScrollBar.Anchor.X.GetMarginMaxSize());
	//Content.AnchorYTypeMarginBoth(0, 0); // Content Y is not determined by Anchor ?
	Content.Make_Anchor_X_Both(nullptr, &ScrollBar);
	Content.Make_Anchor_Y_Both(nullptr, nullptr);
	Content.StackYType = Control::EStackType::Min;

	Control::ChildInsert(Content);
	Control::ChildInsert(ScrollBar);
}



void UI::Control_::ScrollBox::ChildInsert(Control & control)
{
	Content.ChildInsert(control);
}
void UI::Control_::ScrollBox::ChildRemove(Control & control)
{
	Content.ChildRemove(control);
}
void UI::Control_::ScrollBox::ChildClear()
{
	Content.ChildClear();
}



void UI::Control_::ScrollBox::ScrollNone()
{
	VectorF2 scroll_bar_size = ScrollBar.BoxDisplay().Size();
	ScrollBar.NubSize.Y = scroll_bar_size.Y / 2.0f;
	ScrollBar.ValueRange.Min.Y = 0.0f;
	ScrollBar.ValueRange.Max.Y = 1.0f;
	ScrollBar.SetValueY(0.5f);
	ScrollBar.Disable();
}
void UI::Control_::ScrollBox::ScrollCalc()
{
	if (Content.Children.Count() == 0)
	{
		ScrollNone();
		return;
	}

	Content.StackSizeUpdate(); // this should be done automatically ? (when stack changes)
	VectorF2 content_size = Content.BoxContent().Size();
	VectorF2 ratio = Content.StackSize / content_size;

	if (ratio.Y > 1.0f)
	{
		VectorF2 scroll_bar_size = ScrollBar.BoxDisplay().Size();
		ScrollBar.NubSize.Y = scroll_bar_size.Y / ratio.Y;
		ScrollBar.ValueRange.Min.Y = 0.0f;
		ScrollBar.ValueRange.Max.Y = Content.StackSize.Y - content_size.Y;

		VectorF2 value = ScrollBar.GetValue();
		value = ScrollBar.ValueRange.Min.Max(value);
		value = ScrollBar.ValueRange.Max.Min(value);
		ScrollBar.SetValue(value);

		ScrollBar.Enable();
	}
	else
	{
		ScrollNone();
	}

	ScrollBar.NubUpdateRequest();
}
void UI::Control_::ScrollBox::ScrollFunc(float val)
{
	Content.DistPadding.Min.Y = 5.0f - val;
	Content.DistPadding.Max.Y = 5.0f + val;
	Content.BoxChangedRequest();
}



#include "User/MouseArgs.hpp"
#include "User/KeyBoardArgs.hpp"
#include "HoverArgs.hpp"
void UI::Control_::ScrollBox::RelayScroll(ScrollArgs args)
{
	if (ScrollBar.IsEnabled())
	{
		float val = ScrollBar.GetValueY();
		val -= args.Value.Y * 5;
		ScrollBar.SetValueY(val);
	}
}
