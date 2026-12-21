#include "Control/Controls/CheckBox.hpp"
#include "UIManager.hpp"
#include "Control/Form.hpp"
//#include "AnchorEnum.hpp"



UI::Control_::CheckBox::CheckBox()
	: Control()
{
	AnchorXType = EAnchorType::Min;
	AnchorYType = EAnchorType::Min;
	AnchorSize = VectorF2(25, 25);

	Checked = false;

	ColorDefault = ColorF4(1.0f, 0.0f, 0.0f);
	ColorHover = ColorF4(0.75f, 0.0f, 0.0f);

	ColorChecked = ColorF4(0.0f, 1.0f, 0.0f);
	ColorCheckedHover = ColorF4(0.0f, 0.75f, 0.0f);
}



bool UI::Control_::CheckBox::IsChecked()
{
	return Checked;
}
void UI::Control_::CheckBox::Toggle()
{
	Checked = !Checked;
	//ColorUpdateRequest();
}
void UI::Control_::CheckBox::Check(bool state)
{
	Checked = state;
	//ColorUpdateRequest();
}



/*void UI::Control_::CheckBox::ColorUpdate()
{
	if (Manager == nullptr)
	{
		Color = ColorDefault;
	}
	else
	{
		if (Manager -> Hovering != this)
		{
			if (!Checked)
			{
				Color = ColorDefault;
			}
			else
			{
				Color = ColorChecked;
			}
		}
		else
		{
			if (!Checked)
			{
				Color = ColorHover;
			}
			else
			{
				Color = ColorCheckedHover;
			}
		}
	}
}*/
ColorF4 UI::Control_::CheckBox::Color() const
{
	if (IsHovering())
	{
		if (!Checked)
		{
			return ColorHover;
		}
		else
		{
			return ColorCheckedHover;
		}
	}
	else
	{
		if (!Checked)
		{
			return ColorDefault;
		}
		else
		{
			return ColorChecked;
		}
	}
}



#include "User/Args/_Include.hpp"
#include "HoverArgs.hpp"
#include "User/Haptic/Action.hpp"
void UI::Control_::CheckBox::RelayClick(MouseButtonArgs params)
{
	if (!IsInteractible()) { return; }

	if (params.Action == HapticAction::Press)
	{
		Checked = !Checked;
		//ColorUpdateRequest();
		ClickFunc.TryInvoke(params);
	}
}
