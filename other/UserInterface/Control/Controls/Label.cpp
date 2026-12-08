#include "Control/Controls/Label.hpp"
#include "Control/Graphics/Manager.hpp"
//#include "AnchorEnum.hpp"

#include "Text/Manager.hpp"
#include <math.h>



UI::Control_::Label::Label()
	: BaseText()
{
	AnchorXType = EAnchorType::Min;
	AnchorYType = EAnchorType::Min;
	//AnchorSize = VectorF2(50, 20);
	BoxContent_Set_X_Size(50);
	BoxContent_Set_Y_Size(20);

	float padding = 0;
	DistPadding = BoxF2(VectorF2(padding, padding), VectorF2(padding, padding));

	ColorDefault = ColorF4(0.75f, 0.75f, 0.75f);

	AlignmentX = UI::Text::Alignment::Min;
	AlignmentY = UI::Text::Alignment::Min;
}
