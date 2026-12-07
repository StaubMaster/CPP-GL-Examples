#include "Control/General/Control_Box.hpp"



/*void UI::Control_Box::Anchor_ChangeBox(const BoxF2 & boxO, const BoxF2 & boxI)
{
	VectorF2 size = boxO.Size();
	AnchorDist.Min = +(boxI.Min - boxO.Min);
	AnchorDist.Max = -(boxI.Max - boxO.Max);
	AnchorSize = size - (AnchorDist.Min + AnchorDist.Max);
	AnchorNormal = (AnchorDist.Min + (AnchorSize / 2)) / size;
}*/



float UI::Control_Box::PaddingBox_Get_X_Size() const { return AnchorSize.X - ((SizePadding.Min.X + SizePadding.Max.X) + (SizeBoarder.Min.X + SizeBoarder.Max.X)); }
float UI::Control_Box::PaddingBox_Get_Y_Size() const { return AnchorSize.Y - ((SizePadding.Min.Y + SizePadding.Max.Y) + (SizeBoarder.Min.Y + SizeBoarder.Max.Y)); }

void UI::Control_Box::PaddingBox_Set_X_Size(float val) { AnchorSize.X = val + ((SizePadding.Min.X + SizePadding.Max.X) + (SizeBoarder.Min.X + SizeBoarder.Max.X)); }
void UI::Control_Box::PaddingBox_Set_Y_Size(float val) { AnchorSize.Y = val + ((SizePadding.Min.Y + SizePadding.Max.Y) + (SizeBoarder.Min.Y + SizeBoarder.Max.Y)); }

float UI::Control_Box::MarginBox_Get_X_Min_Min() const { return AnchorDist.Min.X - (SizeMargin.Min.X               ); }
float UI::Control_Box::MarginBox_Get_X_Min_Max() const { return AnchorDist.Min.X + (SizeMargin.Min.X + AnchorSize.X); }
float UI::Control_Box::MarginBox_Get_X_Max_Min() const { return AnchorDist.Max.X - (SizeMargin.Max.X               ); }
float UI::Control_Box::MarginBox_Get_X_Max_Max() const { return AnchorDist.Max.X + (SizeMargin.Max.X + AnchorSize.X); }

float UI::Control_Box::MarginBox_Get_Y_Min_Min() const { return AnchorDist.Min.Y - (SizeMargin.Min.Y               ); }
float UI::Control_Box::MarginBox_Get_Y_Min_Max() const { return AnchorDist.Min.Y + (SizeMargin.Min.Y + AnchorSize.Y); }
float UI::Control_Box::MarginBox_Get_Y_Max_Min() const { return AnchorDist.Max.Y - (SizeMargin.Max.Y               ); }
float UI::Control_Box::MarginBox_Get_Y_Max_Max() const { return AnchorDist.Max.Y + (SizeMargin.Max.Y + AnchorSize.Y); }

void UI::Control_Box::MarginBox_Set_X_Min_Min(float val) { AnchorDist.Min.X = val + (SizeMargin.Min.X               ); }
void UI::Control_Box::MarginBox_Set_X_Min_Max(float val) { AnchorDist.Min.X = val - (SizeMargin.Min.X + AnchorSize.X); }
void UI::Control_Box::MarginBox_Set_X_Max_Min(float val) { AnchorDist.Max.X = val + (SizeMargin.Max.X               ); }
void UI::Control_Box::MarginBox_Set_X_Max_Max(float val) { AnchorDist.Max.X = val - (SizeMargin.Max.X + AnchorSize.X); }

void UI::Control_Box::MarginBox_Set_Y_Min_Min(float val) { AnchorDist.Min.Y = val + (SizeMargin.Min.Y               ); }
void UI::Control_Box::MarginBox_Set_Y_Min_Max(float val) { AnchorDist.Min.Y = val - (SizeMargin.Min.Y + AnchorSize.Y); }
void UI::Control_Box::MarginBox_Set_Y_Max_Min(float val) { AnchorDist.Max.Y = val + (SizeMargin.Max.Y               ); }
void UI::Control_Box::MarginBox_Set_Y_Max_Max(float val) { AnchorDist.Max.Y = val - (SizeMargin.Max.Y + AnchorSize.Y); }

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

////#include "AnchorEnum.hpp"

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

void UI::Control_Box::AnchorUpdateRequest()
{
	AnchorUpdateIsRequested = true;
}
void UI::Control_Box::AnchorUpdate()
{
	if (!MetaIs()) { return; }
	VectorF2 size = MetaBoxContent().Size();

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
	//if (!IsVisible()) { return; } // why is this check here ?

	switch (StackXType)
	{
		case EStackType::None: break;
		default: break;
	}

	switch (StackYType)
	{
		case EStackType::None: break;
		case EStackType::Min: StackUpdate_Y_Min(); break;
		default: break;
	}

	/*
		Control gets hidden
		Parent changes Stack, Stack Size changes
		Parent of Parent Stack Size changes
		...
		this changes Stack Size, which might change Size, which might change Parent Stack / Size
	*/
	/*	change to	:	need to update
		Visibility	:	Parent Stack
		Stack		:	Stack Size
		Stack Size	:	(maybe) Parent Anchor Size
		Anchor Size	:	Parent Stack
	*/
	StackSize_Update();

	switch (StackSizeXType)
	{
		case EStackSizeType::None: break;
		default: break;
	}

	switch (StackSizeYType)
	{
		case EStackSizeType::None: break;
		case EStackSizeType::Both: PaddingBox_Set_Y_Size(StackSize.Y); AnchorUpdateRequest(); break;
		default: break;
	}

	StackUpdateIsRequested = false;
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
		box.Min + SizeBoarder.Min,
		box.Max - SizeBoarder.Max
	);
}
BoxF2 UI::Control_Box::BoxContent() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = BoxCulling();
	return BoxF2(
		box.Min + SizePadding.Min,
		box.Max - SizePadding.Max
	);
}



UI::Control_Box::Control_Box()
	/*: Anchor(
			AnchorSize,
			AnchorDist,
			//SizeMargin,
			//SizeBoarder,
			//SizePadding,
			AnchorNormal
		)*/
{
	AnchorSize = VectorF2(0, 0);
	AnchorDist = BoxF2(VectorF2(0, 0), VectorF2(0, 0));
	AnchorNormal = VectorF2(0, 0);

	float margin = 2.5f;
	float boarder = 2.0f;
	float padding = 2.5f;

	SizeMargin = BoxF2(VectorF2(margin, margin), VectorF2(margin, margin));
	SizeBoarder = BoxF2(VectorF2(boarder, boarder), VectorF2(boarder, boarder));
	SizePadding = BoxF2(VectorF2(padding, padding), VectorF2(padding, padding));
}
