#include "Control/Form.hpp"
#include "Control/Window.hpp"
//#include "AnchorEnum.hpp"



		UI::Manager *			UI::Control_::Form::_Manager()			{ if (Window_ == nullptr) { return nullptr; } return Window_ -> Manager_; }
		UI::Manager *			UI::Control_::Form::_Manager()	const	{ if (Window_ == nullptr) { return nullptr; } return Window_ -> Manager_; }
		UI::Control_::Window *	UI::Control_::Form::_Window()			{ return Window_; }
const	UI::Control_::Window *	UI::Control_::Form::_Window() const		{ return Window_; }
		UI::Control_::Form *	UI::Control_::Form::_Form()				{ return this; }
const	UI::Control_::Form *	UI::Control_::Form::_Form() const		{ return this; }



void UI::Control_::Form::DepthChange(float depth)
{
	DepthOffset_ = depth;
}
float UI::Control_::Form::DepthOffset() const
{
	return DepthOffset_;
}



UI::Control_::Form::Form()
	: Control()
	, IsMovable(true)
	, IsResizable(true)
	, ChangingBoxType(EBoxChangeType::None)
{
	// give this stuff to Base ?
	//AnchorXType = EAnchorType::None;
	//AnchorYType = EAnchorType::None;
	AnchorXType = EAnchorType::Min;
	AnchorYType = EAnchorType::Min;
	//AnchorSize = VectorF2(480, 360);
	//AnchorSize = VectorF2(360, 240);
	BoxContent_Set_X_Size(360);
	BoxContent_Set_Y_Size(240);
	//AnchorNormal = VectorF2(0.5, 0.5);

	ColorDefault = ColorF4(0.75f, 0.75f, 0.75f);
}



UI::Control_::Form::EBoxChangeType UI::Control_::Form::FindChangingArea(VectorF2 mouse) const
{
	BoxF2 changing_area_0 = BoxDisplay();
	BoxF2 changing_area_1;
	changing_area_1.Min = changing_area_0.Min + 10.0f;
	changing_area_1.Max = changing_area_0.Max - 10.0f;

	BoxF2 MinX_Box(VectorF2(changing_area_0.Min.X, changing_area_0.Min.Y), VectorF2(changing_area_1.Min.X, changing_area_0.Max.Y));
	BoxF2 MaxX_Box(VectorF2(changing_area_1.Max.X, changing_area_0.Min.Y), VectorF2(changing_area_0.Max.X, changing_area_0.Max.Y));
	BoxF2 MinY_Box(VectorF2(changing_area_0.Min.X, changing_area_0.Min.Y), VectorF2(changing_area_0.Max.X, changing_area_1.Min.Y));
	BoxF2 MaxY_Box(VectorF2(changing_area_0.Min.X, changing_area_1.Max.Y), VectorF2(changing_area_0.Max.X, changing_area_0.Max.Y));

	bool MinX_Hovering = MinX_Box.ContainsExclusive(mouse).All(true);
	bool MinY_Hovering = MinY_Box.ContainsExclusive(mouse).All(true);
	bool MaxX_Hovering = MaxX_Box.ContainsExclusive(mouse).All(true);
	bool MaxY_Hovering = MaxY_Box.ContainsExclusive(mouse).All(true);

	if (MinX_Hovering || MaxX_Hovering || MinY_Hovering || MaxY_Hovering)
	{
		if (IsResizable)
		{
			if (MinX_Hovering && !(MinY_Hovering || MaxY_Hovering)) { return EBoxChangeType::ResizeMinX; }
			if (MaxX_Hovering && !(MinY_Hovering || MaxY_Hovering)) { return EBoxChangeType::ResizeMaxX; }
			if (MinY_Hovering && !(MinX_Hovering || MaxX_Hovering)) { return EBoxChangeType::ResizeMinY; }
			if (MaxY_Hovering && !(MinX_Hovering || MaxX_Hovering)) { return EBoxChangeType::ResizeMaxY; }
			
			if (MinX_Hovering && MinY_Hovering) { return EBoxChangeType::ResizeMinMin; }
			if (MinX_Hovering && MaxY_Hovering) { return EBoxChangeType::ResizeMinMax; }
			if (MaxX_Hovering && MinY_Hovering) { return EBoxChangeType::ResizeMaxMin; }
			if (MaxX_Hovering && MaxY_Hovering) { return EBoxChangeType::ResizeMaxMax; }
		}
	}
	else
	{
		if (IsMovable)
		{
			return EBoxChangeType::Move;
		}
	}
	return EBoxChangeType::None;
}

void UI::Control_::Form::ChangeAnchorBox(BoxF2 box, EBoxChangeType type)
{
	if (type == EBoxChangeType::None) { return; }
	if (Window_ == nullptr) { return; }

	// when moving, keep size
	// when resizing, keep other side

	BoxF2 meta_box = Window_ -> Box();

	BoxF2 limit_box;
	limit_box.Min = meta_box.Min + DistMargin.Min;
	limit_box.Max = meta_box.Max - DistMargin.Max;

	Bool2 limit_min = box.Min <= limit_box.Min;
	Bool2 limit_max = box.Max >= limit_box.Max;

	EAnchorType anchor_type_x = AnchorXType;
	EAnchorType anchor_type_y = AnchorYType;

	if (type != EBoxChangeType::Move)
	{
		if      ( limit_min.GetX() &&  limit_max.GetX()) { anchor_type_x = EAnchorType::Both; box.Min.X = limit_box.Min.X; box.Max.X = limit_box.Max.X; }
		else if ( limit_min.GetX() && !limit_max.GetX()) { anchor_type_x = EAnchorType::Min;  box.Min.X = limit_box.Min.X;                              }
		else if (!limit_min.GetX() &&  limit_max.GetX()) { anchor_type_x = EAnchorType::Max;  box.Max.X = limit_box.Max.X;                              }

		if      ( limit_min.GetY() &&  limit_max.GetY()) { anchor_type_y = EAnchorType::Both; box.Min.Y = limit_box.Min.Y; box.Max.Y = limit_box.Max.Y; }
		else if ( limit_min.GetY() && !limit_max.GetY()) { anchor_type_y = EAnchorType::Min;  box.Min.Y = limit_box.Min.Y;                              }
		else if (!limit_min.GetY() &&  limit_max.GetY()) { anchor_type_y = EAnchorType::Max;  box.Max.Y = limit_box.Max.Y;                              }
	}
	else
	{
		VectorF2 size = box.Size();

		if      ( limit_min.GetX() &&  limit_max.GetX()) { anchor_type_x = EAnchorType::Both; box.Min.X = limit_box.Min.X; box.Max.X = limit_box.Max.X;    }
		else if ( limit_min.GetX() && !limit_max.GetX()) { anchor_type_x = EAnchorType::Min;  box.Min.X = limit_box.Min.X; box.Max.X = box.Min.X + size.X; }
		else if (!limit_min.GetX() &&  limit_max.GetX()) { anchor_type_x = EAnchorType::Max;  box.Max.X = limit_box.Max.X; box.Min.X = box.Max.X - size.X; }

		if      ( limit_min.GetY() &&  limit_max.GetY()) { anchor_type_y = EAnchorType::Both; box.Min.Y = limit_box.Min.Y; box.Max.Y = limit_box.Max.Y;    }
		else if ( limit_min.GetY() && !limit_max.GetY()) { anchor_type_y = EAnchorType::Min;  box.Min.Y = limit_box.Min.Y; box.Max.Y = box.Min.Y + size.Y; }
		else if (!limit_min.GetY() &&  limit_max.GetY()) { anchor_type_y = EAnchorType::Max;  box.Max.Y = limit_box.Max.Y; box.Min.Y = box.Max.Y - size.Y; }
	}

	VectorF2 meta_size = meta_box.Size();
	AnchorXType = anchor_type_x;
	AnchorYType = anchor_type_y;
	AnchorDist.Min = +(box.Min - meta_box.Min);
	AnchorDist.Max = -(box.Max - meta_box.Max);
	AnchorSize = meta_size - (AnchorDist.Min + AnchorDist.Max);
	//AnchorNormal = (AnchorDist.Min + (AnchorSize / 2)) / meta_size;
	BoxChangedRequest();
}



#include "UIManager.hpp"
#include "User/Args/_Include.hpp"
#include "HoverArgs.hpp"
#include "User/Haptic/Action.hpp"
#include "User/CursorManager.hpp"
/* put into Manager
	Cursors flicked when moving
	put into Manager, Cursor should stay the same until changing ends
	dont do any Events (drag/move) while changing
*/
void UI::Control_::Form::RelayHover(HoverArgs args)
{
	/*if (args == HoverArgs::Enter)
	{
		Manager -> Cursor.UseResizeH();
	}*/
	if (args.Type == HoverType::Move)
	{
		//EBoxChangeType type = FindChangingArea(_Manager() -> Cursor.Position);
		EBoxChangeType type = FindChangingArea(args.Position.Buffer.Corner);
		if (type == EBoxChangeType::Move) { _Manager() -> Cursor.UseNull(); }
		else if (type == EBoxChangeType::ResizeMinX) { _Manager() -> Cursor.UseBoxEdge(0); }
		else if (type == EBoxChangeType::ResizeMinY) { _Manager() -> Cursor.UseBoxEdge(1); }
		else if (type == EBoxChangeType::ResizeMaxX) { _Manager() -> Cursor.UseBoxEdge(2); }
		else if (type == EBoxChangeType::ResizeMaxY) { _Manager() -> Cursor.UseBoxEdge(3); }
		else if (type == EBoxChangeType::ResizeMinMin) { _Manager() -> Cursor.UseBoxCorn(0); }
		else if (type == EBoxChangeType::ResizeMaxMin) { _Manager() -> Cursor.UseBoxCorn(1); }
		else if (type == EBoxChangeType::ResizeMinMax) { _Manager() -> Cursor.UseBoxCorn(2); }
		else if (type == EBoxChangeType::ResizeMaxMax) { _Manager() -> Cursor.UseBoxCorn(3); }
		else { _Manager() -> Cursor.UseNull(); }
	}
	if (args.Type == HoverType::Leave)
	{
		_Manager() -> Cursor.UseNull();
	}
}
void UI::Control_::Form::RelayDrag(MouseDragArgs args)
{
	// Check that no Control is being Hovered
	if (args.Type == DragType::Start)
	{
		ChangingBoxRel.Min = args.Position.Buffer.Corner - BoxDisplay().Min;
		ChangingBoxRel.Max = args.Position.Buffer.Corner - BoxDisplay().Max;

		/* Resize area
			in vscode, the cursor needs to be a bit inside of the window to resize
			in firefox, the cursor needs to be a bit outside of the window to resize
		*/

		ChangingBoxType = FindChangingArea(args.Position.Buffer.Corner);
	}
	else if (args.Type == DragType::Drag)
	{
		// when changing would make the Box go outside of the Window
		// keep it inside of the Window (with MBP) and lock it to that Edge
		// when changing makes a Edge of the Box be away from whe Window Boarder
		// make it unlocked from that Edge
		// also make things lock to eachother ?

		if (ChangingBoxType != EBoxChangeType::None)
		{
			const VectorF2 & mouse = args.Position.Buffer.Corner;
			//BoxF2 box = BoxDisplay();
			BoxF2 box = BoxExpanse();
			if (ChangingBoxType == EBoxChangeType::Move)
			{
				box.Min = mouse - ChangingBoxRel.Min;
				box.Max = mouse - ChangingBoxRel.Max;
			}
			else if (ChangingBoxType == EBoxChangeType::ResizeMinX) { box.Min.X = mouse.X; }
			else if (ChangingBoxType == EBoxChangeType::ResizeMaxX) { box.Max.X = mouse.X; }
			else if (ChangingBoxType == EBoxChangeType::ResizeMinY) { box.Min.Y = mouse.Y; }
			else if (ChangingBoxType == EBoxChangeType::ResizeMaxY) { box.Max.Y = mouse.Y; }
			else if (ChangingBoxType == EBoxChangeType::ResizeMinMin) { box.Min.X = mouse.X; box.Min.Y = mouse.Y; }
			else if (ChangingBoxType == EBoxChangeType::ResizeMinMax) { box.Min.X = mouse.X; box.Max.Y = mouse.Y; }
			else if (ChangingBoxType == EBoxChangeType::ResizeMaxMin) { box.Max.X = mouse.X; box.Min.Y = mouse.Y; }
			else if (ChangingBoxType == EBoxChangeType::ResizeMaxMax) { box.Max.X = mouse.X; box.Max.Y = mouse.Y; }
			ChangeAnchorBox(box, ChangingBoxType);
		}
	}
	else if (args.Type == DragType::Stop)
	{
		ChangingBoxType = EBoxChangeType::None;
	}
}
