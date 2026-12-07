#include "Control/Controls/GroupBox.hpp"
//#include "AnchorEnum.hpp"



UI::Control_::GroupBox::GroupBox()
	: Control()
{
	AnchorXType = EAnchorType::None;
	AnchorYType = EAnchorType::None;
	AnchorSize = VectorF2(120, 120);
	ColorDefault = ColorF4(0.75f, 0.75f, 0.75f);
}
