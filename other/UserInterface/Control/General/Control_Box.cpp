#include "Control/General/Control_Box.hpp"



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
		case ESizeLimitType::Both: BoxContent_Set_Y_Size(StackSize.Y); break;
		default: changeY = false; break;
	}

	if (changeX || changeY)
	{
		BoxChangedRequest();
		// Parent.StackUpdateRequest()
	}

	SizeLimitUpdateIsRequested = false;
}



BoxF2 UI::Control_Box::BoxExpanse() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 meta_box = MetaBoxContent();
	BoxF2 box;
	switch (AnchorXType)
	{
		case EAnchorType::None:
			break;
		case EAnchorType::Min:
			box.Min.X = meta_box.Min.X + (AnchorDist.Min.X);
			box.Max.X = meta_box.Min.X + (AnchorDist.Min.X + AnchorSize.X);
			break;
		case EAnchorType::Max:
			box.Min.X = meta_box.Max.X - (AnchorDist.Max.X + AnchorSize.X);
			box.Max.X = meta_box.Max.X - (AnchorDist.Max.X);
			break;
		case EAnchorType::Both:
			box.Min.X = meta_box.Min.X + (AnchorDist.Min.X);
			box.Max.X = meta_box.Max.X - (AnchorDist.Max.X);
			break;
		default:
			break;
	}
	switch (AnchorYType)
	{
		case EAnchorType::None:
			break;
		case EAnchorType::Min:
			box.Min.Y = meta_box.Min.Y + (AnchorDist.Min.Y);
			box.Max.Y = meta_box.Min.Y + (AnchorDist.Min.Y + AnchorSize.Y);
			break;
		case EAnchorType::Max:
			box.Min.Y = meta_box.Max.Y - (AnchorDist.Max.Y + AnchorSize.Y);
			box.Max.Y = meta_box.Max.Y - (AnchorDist.Max.Y);
			break;
		case EAnchorType::Both:
			box.Min.Y = meta_box.Min.Y + (AnchorDist.Min.Y);
			box.Max.Y = meta_box.Max.Y - (AnchorDist.Max.Y);
			break;
		default:
			break;
	}
	return box;
	/*BoxF2 box = MetaBoxContent();
	return BoxF2(
		box.Min + AnchorDist.Min,
		box.Max - AnchorDist.Max
	);*/
}
BoxF2 UI::Control_Box::BoxDisplay() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = BoxExpanse();
	return BoxF2(
		box.Min + DistMargin.Min,
		box.Max - DistMargin.Max
	);
}
BoxF2 UI::Control_Box::BoxCulling() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = BoxDisplay();
	return BoxF2(
		box.Min + DistBoarder.Min,
		box.Max - DistBoarder.Max
	);
}
BoxF2 UI::Control_Box::BoxContent() const
{
	if (!MetaIs()) { return BoxF2(); }
	BoxF2 box = BoxCulling();
	return BoxF2(
		box.Min + DistPadding.Min,
		box.Max - DistPadding.Max
	);
}



void UI::Control_Box::BoxChangedRequest()
{
	BoxChangedIsRequested = true;
}
void UI::Control_Box::BoxChanged()
{
}



UI::Control_Box::Control_Box()
{
	float margin = 2.5f;
	//float boarder = 2.0f;
	float boarder = 10.0f;
	float padding = 2.5f;
	DistMargin = BoxF2(VectorF2(margin, margin), VectorF2(margin, margin));
	DistBoarder = BoxF2(VectorF2(boarder, boarder), VectorF2(boarder, boarder));
	DistPadding = BoxF2(VectorF2(padding, padding), VectorF2(padding, padding));
}



float UI::Control_Box::BoxContent_Get_X_Size() const { return AnchorSize.X - ((DistMargin.Min.X + DistMargin.Max.X) + (DistBoarder.Min.X + DistBoarder.Max.X) + (DistPadding.Min.X + DistPadding.Max.X)); }
float UI::Control_Box::BoxContent_Get_Y_Size() const { return AnchorSize.Y - ((DistMargin.Min.Y + DistMargin.Max.Y) + (DistBoarder.Min.Y + DistBoarder.Max.Y) + (DistPadding.Min.Y + DistPadding.Max.Y)); }

void UI::Control_Box::BoxContent_Set_X_Size(float val) { AnchorSize.X = val + ((DistMargin.Min.X + DistMargin.Max.X) + (DistBoarder.Min.X + DistBoarder.Max.X) + (DistPadding.Min.X + DistPadding.Max.X)); }
void UI::Control_Box::BoxContent_Set_Y_Size(float val) { AnchorSize.Y = val + ((DistMargin.Min.Y + DistMargin.Max.Y) + (DistBoarder.Min.Y + DistBoarder.Max.Y) + (DistPadding.Min.Y + DistPadding.Max.Y)); }



float UI::Control_Box::BoxExpanse_Get_X_Min_Min() const { return AnchorDist.Min.X               ; }
float UI::Control_Box::BoxExpanse_Get_X_Min_Max() const { return AnchorDist.Min.X + AnchorSize.X; }
float UI::Control_Box::BoxExpanse_Get_X_Max_Min() const { return AnchorDist.Max.X               ; }
float UI::Control_Box::BoxExpanse_Get_X_Max_Max() const { return AnchorDist.Max.X + AnchorSize.X; }

float UI::Control_Box::BoxExpanse_Get_Y_Min_Min() const { return AnchorDist.Min.Y               ; }
float UI::Control_Box::BoxExpanse_Get_Y_Min_Max() const { return AnchorDist.Min.Y + AnchorSize.Y; }
float UI::Control_Box::BoxExpanse_Get_Y_Max_Min() const { return AnchorDist.Max.Y               ; }
float UI::Control_Box::BoxExpanse_Get_Y_Max_Max() const { return AnchorDist.Max.Y + AnchorSize.Y; }

void UI::Control_Box::BoxExpanse_Set_X_Min_Min(float val) { AnchorDist.Min.X = val               ; }
void UI::Control_Box::BoxExpanse_Set_X_Min_Max(float val) { AnchorDist.Min.X = val + AnchorSize.X; }
void UI::Control_Box::BoxExpanse_Set_X_Max_Min(float val) { AnchorDist.Max.X = val               ; }
void UI::Control_Box::BoxExpanse_Set_X_Max_Max(float val) { AnchorDist.Max.X = val + AnchorSize.X; }

void UI::Control_Box::BoxExpanse_Set_Y_Min_Min(float val) { AnchorDist.Min.Y = val               ; }
void UI::Control_Box::BoxExpanse_Set_Y_Min_Max(float val) { AnchorDist.Min.Y = val + AnchorSize.Y; }
void UI::Control_Box::BoxExpanse_Set_Y_Max_Min(float val) { AnchorDist.Max.Y = val               ; }
void UI::Control_Box::BoxExpanse_Set_Y_Max_Max(float val) { AnchorDist.Max.Y = val + AnchorSize.Y; }



static float sBoxExpanse_Get_X_Min_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> BoxExpanse_Get_X_Min_Max();
	return 0.0f;
}
static float sBoxExpanse_Get_X_Max_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> BoxExpanse_Get_X_Max_Max();
	return 0.0f;
}
static float sBoxExpanse_Get_Y_Min_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> BoxExpanse_Get_Y_Min_Max();
	return 0.0f;
}
static float sBoxExpanse_Get_Y_Max_Max(const UI::Control_Box * other)
{
	if (other != nullptr)
		return other -> BoxExpanse_Get_Y_Max_Max();
	return 0.0f;
}



void UI::Control_Box::Make_Anchor_X_Min(const Control_Box * other)
{
	AnchorXType = EAnchorType::Min;
	BoxExpanse_Set_X_Min_Min(sBoxExpanse_Get_X_Min_Max(other));
}
void UI::Control_Box::Make_Anchor_X_Min(const Control_Box * other, float size)
{
	AnchorXType = EAnchorType::Min;
	BoxExpanse_Set_X_Min_Min(sBoxExpanse_Get_X_Min_Max(other));
	BoxContent_Set_X_Size(size);
}
void UI::Control_Box::Make_Anchor_X_Max(const Control_Box * other)
{
	AnchorXType = EAnchorType::Max;
	BoxExpanse_Set_X_Max_Min(sBoxExpanse_Get_X_Max_Max(other));
}
void UI::Control_Box::Make_Anchor_X_Max(const Control_Box * other, float size)
{
	AnchorXType = EAnchorType::Max;
	BoxExpanse_Set_X_Max_Min(sBoxExpanse_Get_X_Max_Max(other));
	BoxContent_Set_X_Size(size);
}
void UI::Control_Box::Make_Anchor_X_Both(const Control_Box * other_min, const Control_Box * other_max)
{
	AnchorXType = EAnchorType::Both;
	BoxExpanse_Set_X_Min_Min(sBoxExpanse_Get_X_Min_Max(other_min));
	BoxExpanse_Set_X_Max_Min(sBoxExpanse_Get_X_Max_Max(other_max));
}

void UI::Control_Box::Make_Anchor_Y_Min(const Control_Box * other)
{
	AnchorYType = EAnchorType::Min;
	BoxExpanse_Set_Y_Min_Min(sBoxExpanse_Get_Y_Min_Max(other));
}
void UI::Control_Box::Make_Anchor_Y_Min(const Control_Box * other, float size)
{
	AnchorYType = EAnchorType::Min;
	BoxExpanse_Set_Y_Min_Min(sBoxExpanse_Get_Y_Min_Max(other));
	BoxContent_Set_Y_Size(size);
}
void UI::Control_Box::Make_Anchor_Y_Max(const Control_Box * other)
{
	AnchorYType = EAnchorType::Max;
	BoxExpanse_Set_Y_Max_Min(sBoxExpanse_Get_Y_Max_Max(other));
}
void UI::Control_Box::Make_Anchor_Y_Max(const Control_Box * other, float size)
{
	AnchorYType = EAnchorType::Max;
	BoxExpanse_Set_Y_Max_Min(sBoxExpanse_Get_Y_Max_Max(other));
	BoxContent_Set_Y_Size(size);
}
void UI::Control_Box::Make_Anchor_Y_Both(const Control_Box * other_min, const Control_Box * other_max)
{
	AnchorYType = EAnchorType::Both;
	BoxExpanse_Set_Y_Min_Min(sBoxExpanse_Get_Y_Min_Max(other_min));
	BoxExpanse_Set_Y_Max_Min(sBoxExpanse_Get_Y_Max_Max(other_max));
}
