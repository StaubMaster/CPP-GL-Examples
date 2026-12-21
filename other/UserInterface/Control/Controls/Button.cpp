#include "Control/Controls/Button.hpp"
//#include "AnchorEnum.hpp"
#include "User/Args/_Include.hpp"
#include "Text/Manager.hpp"
#include <math.h>



ColorF4 UI::Control_::Button::Color() const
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



UI::Control_::Button::Button()
	: BaseText()
{
	AnchorXType = EAnchorType::Min;
	AnchorYType = EAnchorType::Min;
	//AnchorSize = VectorF2(75, 20);
	BoxContent_Set_X_Size(75);
	BoxContent_Set_Y_Size(20);

	float padding = 0;
	DistPadding = BoxF2(VectorF2(padding, padding), VectorF2(padding, padding));

	ColorDefault = ColorF4(0.625f, 0.625f, 0.625f);
	ColorHover = ColorF4(0.5f, 0.5f, 0.5f);

	TextObjectData.CharacterSize = VectorF2(16);
	TextObjectData.Color0 = ColorF4(0, 0, 0);
	TextObjectData.Color1 = ColorF4(0, 0, 0);

	AlignmentX = UI::Text::Alignment::Mid;
	AlignmentY = UI::Text::Alignment::Mid;

}



void UI::Control_::Button::RelayClick(MouseButtonArgs params)
{
	if (!IsInteractible()) { return; }
	ClickFunc.TryInvoke(params);
}
