#include "Control/General/Control_Box.hpp"



void UI::Control_Box::AnchorUpdateRequest()
{
	AnchorUpdateIsRequested = true;
}
void UI::Control_Box::AnchorUpdate()
{
	if (!MetaIs()) { return; }
	VectorF2 size = MetaBoxContent().Size();
	/* calculate Content.Size without full Anchor

		Differance =
			+ (Boarder.Max + Boarder.Min)
			+ (Padding.Max + Padding.Min)
		;

		if (Both)
		{
			Content.Size =
				Parent.Content.Size
				- (Dist.Max + Dist.Min)
				- Differance
			;
		}
		if (Min || Max)
		{
			Content.Size =
				Size
				- Differance
			;
		}
		if (None)
		{
			Content.Size =
				Size
				- Differance
			; not sure ?
		}
	*/

	switch (AnchorXType)
	{
		case EAnchorType::None:
			AnchorDist.Min.X = (size.X * AnchorNormal.X) - (AnchorSize.X / 2);
			AnchorDist.Max.X = size.X - (AnchorDist.Min.X + AnchorSize.X);
			break;
		case EAnchorType::Min:
			AnchorDist.Max.X = size.X - (AnchorDist.Min.X + AnchorSize.X);
			AnchorNormal.X = (AnchorDist.Min.X + (AnchorSize.X / 2)) / size.X;
			break;
		case EAnchorType::Max:
			AnchorDist.Min.X = size.X - (AnchorDist.Max.X + AnchorSize.X);
			AnchorNormal.X = (AnchorDist.Min.X + (AnchorSize.X / 2)) / size.X;
			break;
		case EAnchorType::Both:
			AnchorSize.X = size.X - (AnchorDist.Min.X + AnchorDist.Max.X);
			AnchorNormal.X = (AnchorDist.Min.X + (AnchorSize.X / 2)) / size.X;
			break;
		default: break;
	}

	switch (AnchorYType)
	{
		case EAnchorType::None:
			AnchorDist.Min.Y = (size.Y * AnchorNormal.Y) - (AnchorSize.Y / 2);
			AnchorDist.Max.Y = size.Y - (AnchorDist.Min.Y + AnchorSize.Y);
			break;
		case EAnchorType::Min:
			AnchorDist.Max.Y = size.Y - (AnchorDist.Min.Y + AnchorSize.Y);
			AnchorNormal.Y = (AnchorDist.Min.Y + (AnchorSize.Y / 2)) / size.Y;
			break;
		case EAnchorType::Max:
			AnchorDist.Min.Y = size.Y - (AnchorDist.Max.Y + AnchorSize.Y);
			AnchorNormal.Y = (AnchorDist.Min.Y + (AnchorSize.Y / 2)) / size.Y;
			break;
		case EAnchorType::Both:
			AnchorSize.Y = size.Y - (AnchorDist.Min.Y + AnchorDist.Max.Y);
			AnchorNormal.Y = (AnchorDist.Min.Y + (AnchorSize.Y / 2)) / size.Y;
			break;
		default: break;
	}

	AnchorUpdateIsRequested = false;
}

void UI::Control_Box::StackUpdateRequest()
{
	StackUpdateIsRequested = true;
}
void UI::Control_Box::StackUpdate()
{
	bool changeX = true;
	switch (StackXType)
	{
		case EStackType::None: changeX = false; break;
		default: changeX = false; break;
	}

	bool changeY = true;
	switch (StackYType)
	{
		case EStackType::None: changeY = false; break;
		case EStackType::Min: StackUpdate_Y_Min(); break;
		default: changeY = false; break;
	}

	if (changeX || changeY)
	{
		StackSizeUpdate();
		SizeLimitUpdateRequest();
	}

	StackUpdateIsRequested = false;
}

void UI::Control_Box::SizeLimitUpdateRequest()
{
	SizeLimitUpdateIsRequested = true;
}
void UI::Control_Box::SizeLimitUpdate()
{
	bool changeX = true;
	switch (SizeLimitXType)
	{
		case ESizeLimitType::None: changeX = false; break;
		default: changeX = false; break;
	}

	bool changeY = true;
	switch (SizeLimitYType)
	{
		case ESizeLimitType::None: changeY = false; break;
		case ESizeLimitType::Both: PaddingBox_Set_Y_Size(StackSize.Y); break;
		default: changeY = false; break;
	}

	if (changeX || changeY)
	{
		AnchorUpdateRequest();
		// Parent.StackUpdateRequest()
	}

	SizeLimitUpdateIsRequested = false;
}



BoxF2 UI::Control_Box::BoxDisplay() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = MetaBoxContent();
	return BoxF2(
		box.Min + AnchorDist.Min,
		box.Max - AnchorDist.Max
	);
}
BoxF2 UI::Control_Box::BoxCulling() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = BoxDisplay();
	return BoxF2(
		box.Min + BoxBoarder.Min,
		box.Max - BoxBoarder.Max
	);
}
BoxF2 UI::Control_Box::BoxContent() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = BoxCulling();
	return BoxF2(
		box.Min + BoxPadding.Min,
		box.Max - BoxPadding.Max
	);
}
BoxF2 UI::Control_Box::BoxExpanse() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = BoxDisplay();
	return BoxF2(
		box.Min - BoxMargin.Min,
		box.Max + BoxMargin.Max
	);
}



UI::Control_Box::Control_Box()
{
	AnchorDist = BoxF2(VectorF2(0, 0), VectorF2(0, 0));
	AnchorSize = VectorF2(0, 0);
	AnchorNormal = VectorF2(0, 0);

	float margin = 2.5f;
	float boarder = 2.0f;
	float padding = 2.5f;

	BoxMargin = BoxF2(VectorF2(margin, margin), VectorF2(margin, margin));
	BoxBoarder = BoxF2(VectorF2(boarder, boarder), VectorF2(boarder, boarder));
	BoxPadding = BoxF2(VectorF2(padding, padding), VectorF2(padding, padding));
}



float UI::Control_Box::PaddingBox_Get_X_Size() const { return AnchorSize.X - ((BoxPadding.Min.X + BoxPadding.Max.X) + (BoxBoarder.Min.X + BoxBoarder.Max.X)); }
float UI::Control_Box::PaddingBox_Get_Y_Size() const { return AnchorSize.Y - ((BoxPadding.Min.Y + BoxPadding.Max.Y) + (BoxBoarder.Min.Y + BoxBoarder.Max.Y)); }

void UI::Control_Box::PaddingBox_Set_X_Size(float val) { AnchorSize.X = val + ((BoxPadding.Min.X + BoxPadding.Max.X) + (BoxBoarder.Min.X + BoxBoarder.Max.X)); }
void UI::Control_Box::PaddingBox_Set_Y_Size(float val) { AnchorSize.Y = val + ((BoxPadding.Min.Y + BoxPadding.Max.Y) + (BoxBoarder.Min.Y + BoxBoarder.Max.Y)); }

float UI::Control_Box::MarginBox_Get_X_Min_Min() const { return AnchorDist.Min.X - (BoxMargin.Min.X               ); }
float UI::Control_Box::MarginBox_Get_X_Min_Max() const { return AnchorDist.Min.X + (BoxMargin.Min.X + AnchorSize.X); }
float UI::Control_Box::MarginBox_Get_X_Max_Min() const { return AnchorDist.Max.X - (BoxMargin.Max.X               ); }
float UI::Control_Box::MarginBox_Get_X_Max_Max() const { return AnchorDist.Max.X + (BoxMargin.Max.X + AnchorSize.X); }

float UI::Control_Box::MarginBox_Get_Y_Min_Min() const { return AnchorDist.Min.Y - (BoxMargin.Min.Y               ); }
float UI::Control_Box::MarginBox_Get_Y_Min_Max() const { return AnchorDist.Min.Y + (BoxMargin.Min.Y + AnchorSize.Y); }
float UI::Control_Box::MarginBox_Get_Y_Max_Min() const { return AnchorDist.Max.Y - (BoxMargin.Max.Y               ); }
float UI::Control_Box::MarginBox_Get_Y_Max_Max() const { return AnchorDist.Max.Y + (BoxMargin.Max.Y + AnchorSize.Y); }

void UI::Control_Box::MarginBox_Set_X_Min_Min(float val) { AnchorDist.Min.X = val + (BoxMargin.Min.X               ); }
void UI::Control_Box::MarginBox_Set_X_Min_Max(float val) { AnchorDist.Min.X = val - (BoxMargin.Min.X + AnchorSize.X); }
void UI::Control_Box::MarginBox_Set_X_Max_Min(float val) { AnchorDist.Max.X = val + (BoxMargin.Max.X               ); }
void UI::Control_Box::MarginBox_Set_X_Max_Max(float val) { AnchorDist.Max.X = val - (BoxMargin.Max.X + AnchorSize.X); }

void UI::Control_Box::MarginBox_Set_Y_Min_Min(float val) { AnchorDist.Min.Y = val + (BoxMargin.Min.Y               ); }
void UI::Control_Box::MarginBox_Set_Y_Min_Max(float val) { AnchorDist.Min.Y = val - (BoxMargin.Min.Y + AnchorSize.Y); }
void UI::Control_Box::MarginBox_Set_Y_Max_Min(float val) { AnchorDist.Max.Y = val + (BoxMargin.Max.Y               ); }
void UI::Control_Box::MarginBox_Set_Y_Max_Max(float val) { AnchorDist.Max.Y = val - (BoxMargin.Max.Y + AnchorSize.Y); }



static float sMarginBox_Get_X_Min_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> MarginBox_Get_X_Min_Max();
	return 0.0f;
}
static float sMarginBox_Get_X_Max_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> MarginBox_Get_X_Max_Max();
	return 0.0f;
}
static float sMarginBox_Get_Y_Min_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> MarginBox_Get_Y_Min_Max();
	return 0.0f;
}
static float sMarginBox_Get_Y_Max_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> MarginBox_Get_Y_Max_Max();
	return 0.0f;
}

void UI::Control_Box::Make_Anchor_X_Min(const Control_Box * other)
{
	AnchorXType = EAnchorType::Min;
	MarginBox_Set_X_Min_Min(sMarginBox_Get_X_Min_Max(other));
}
void UI::Control_Box::Make_Anchor_X_Min(const Control_Box * other, float size)
{
	AnchorXType = EAnchorType::Min;
	MarginBox_Set_X_Min_Min(sMarginBox_Get_X_Min_Max(other));
	AnchorSize.X = size;
}
void UI::Control_Box::Make_Anchor_X_Max(const Control_Box * other)
{
	AnchorXType = EAnchorType::Max;
	MarginBox_Set_X_Max_Min(sMarginBox_Get_X_Max_Max(other));
}
void UI::Control_Box::Make_Anchor_X_Max(const Control_Box * other, float size)
{
	AnchorXType = EAnchorType::Max;
	MarginBox_Set_X_Max_Min(sMarginBox_Get_X_Max_Max(other));
	AnchorSize.X = size;
}
void UI::Control_Box::Make_Anchor_X_Both(const Control_Box * other_min, const Control_Box * other_max)
{
	AnchorXType = EAnchorType::Both;
	MarginBox_Set_X_Min_Min(sMarginBox_Get_X_Min_Max(other_min));
	MarginBox_Set_X_Max_Min(sMarginBox_Get_X_Max_Max(other_max));
}

void UI::Control_Box::Make_Anchor_Y_Min(const Control_Box * other)
{
	AnchorYType = EAnchorType::Min;
	MarginBox_Set_Y_Min_Min(sMarginBox_Get_Y_Min_Max(other));
}
void UI::Control_Box::Make_Anchor_Y_Min(const Control_Box * other, float size)
{
	AnchorYType = EAnchorType::Min;
	MarginBox_Set_Y_Min_Min(sMarginBox_Get_Y_Min_Max(other));
	AnchorSize.Y = size;
}
void UI::Control_Box::Make_Anchor_Y_Max(const Control_Box * other)
{
	AnchorYType = EAnchorType::Max;
	MarginBox_Set_Y_Max_Min(sMarginBox_Get_Y_Max_Max(other));
}
void UI::Control_Box::Make_Anchor_Y_Max(const Control_Box * other, float size)
{
	AnchorYType = EAnchorType::Max;
	MarginBox_Set_Y_Max_Min(sMarginBox_Get_Y_Max_Max(other));
	AnchorSize.Y = size;
}
void UI::Control_Box::Make_Anchor_Y_Both(const Control_Box * other_min, const Control_Box * other_max)
{
	AnchorYType = EAnchorType::Both;
	MarginBox_Set_Y_Min_Min(sMarginBox_Get_Y_Min_Max(other_min));
	MarginBox_Set_Y_Max_Min(sMarginBox_Get_Y_Max_Max(other_max));
}
