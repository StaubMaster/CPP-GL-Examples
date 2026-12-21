#include "SplineSegment3DControl.hpp"

#include "User/MouseArgs.hpp"

#include <iostream>



UI::Control::SplineSegment3D::SplineSegment3D() :
	T_Slider(),
	C_Slider(),
	B_Slider(),
	T_Text(),
	C_Text(),
	B_Text(),
	Prev_Button(),
	Next_Button(),
	Prev_Text(),
	Next_Text(),
	//Object(NULL)
	TCB(nullptr)
{
	float x = 0;
	float y = 0;

	T_Slider.AnchorXTypeMin(0, 160);
	T_Slider.AnchorYTypeMin(y);
	x = T_Slider.Anchor.X.GetMinSize();

	T_Text.AnchorXTypeBoth(x, 0);
	T_Text.AnchorYTypeMin(y);
	y = T_Slider.Anchor.Y.GetMinSize();

	C_Slider.AnchorXTypeMin(0, 160);
	C_Slider.AnchorYTypeMin(y);
	x = C_Slider.Anchor.X.GetMinSize();

	C_Text.AnchorXTypeBoth(x, 0);
	C_Text.AnchorYTypeMin(y);
	y = C_Slider.Anchor.Y.GetMinSize();

	B_Slider.AnchorXTypeMin(0, 160);
	B_Slider.AnchorYTypeMin(y);
	x = B_Slider.Anchor.X.GetMinSize();

	B_Text.AnchorXTypeBoth(x, 0);
	B_Text.AnchorYTypeMin(y);
	y = B_Slider.Anchor.Y.GetMinSize();

	Prev_Button.AnchorXTypeMin(0);
	Prev_Button.AnchorYTypeMin(y);
	x = Prev_Button.Anchor.X.GetMinSize();

	Prev_Text.AnchorXTypeBoth(x, 0);
	Prev_Text.AnchorYTypeMin(y);
	y = Prev_Text.Anchor.Y.GetMinSize();

	Next_Button.AnchorXTypeMin(0);
	Next_Button.AnchorYTypeMin(y);
	x = Next_Button.Anchor.X.GetMinSize();

	Next_Text.AnchorXTypeBoth(x, 0);
	Next_Text.AnchorYTypeMin(y);
	y = Next_Text.Anchor.Y.GetMinSize();

	T_Slider.ValueMin = -2.0f;
	C_Slider.ValueMin = -2.0f;
	B_Slider.ValueMin = -2.0f;

	T_Slider.ValueMax = +2.0f;
	C_Slider.ValueMax = +2.0f;
	B_Slider.ValueMax = +2.0f;

	T_Slider.ValueResolution = 0.1f;
	C_Slider.ValueResolution = 0.1f;
	B_Slider.ValueResolution = 0.1f;

	T_Text.ReadOnly = true;
	C_Text.ReadOnly = true;
	B_Text.ReadOnly = true;

	Next_Text.ReadOnly = true;
	Prev_Text.ReadOnly = true;

	T_Slider.ValueChangedFunc.Assign(this, &UI::Control::SplineSegment3D::SplineSegment3D::T_Slider_CallBack_Func);
	C_Slider.ValueChangedFunc.Assign(this, &UI::Control::SplineSegment3D::SplineSegment3D::C_Slider_CallBack_Func);
	B_Slider.ValueChangedFunc.Assign(this, &UI::Control::SplineSegment3D::SplineSegment3D::B_Slider_CallBack_Func);
	Next_Button.ClickFunc.Assign(this, &UI::Control::SplineSegment3D::SplineSegment3D::Next_Button_CallBack_Func);
	Prev_Button.ClickFunc.Assign(this, &UI::Control::SplineSegment3D::SplineSegment3D::Prev_Button_CallBack_Func);

	ChildInsert(&T_Slider);
	ChildInsert(&T_Text);
	ChildInsert(&C_Slider);
	ChildInsert(&C_Text);
	ChildInsert(&B_Slider);
	ChildInsert(&B_Text);

	ChildInsert(&Next_Button);
	ChildInsert(&Next_Text);
	ChildInsert(&Prev_Button);
	ChildInsert(&Prev_Text);

	AnchorXType = EAnchorType::Min;
	AnchorYType = EAnchorType::Min;
	Anchor.X.SetMinDist(0);
	Anchor.Y.SetMinDist(0);
	Anchor.X.SetSize(320);
	Anchor.Y.SetSize((25 + 5 * 2) * 5);
}
UI::Control::SplineSegment3D::~SplineSegment3D()
{ }



/*void UI::Control::SplineSegment3D::ChangeObject(::SplineSegment3D * obj)
{
	Object = obj;
	T_Slider.SetValue(Object -> T);
	C_Slider.SetValue(Object -> C);
	B_Slider.SetValue(Object -> B);
	if (Object -> Prev == NULL) { Prev_Text.SetText("Prev:false"); } else { Prev_Text.SetText("Prev:true"); }
	if (Object -> Next == NULL) { Next_Text.SetText("Next:false"); } else { Next_Text.SetText("Next:true"); }
}*/
void UI::Control::SplineSegment3D::ChangeObject(::CubicSpline3D::FactorsTCB * obj)
{
	TCB = obj;
	T_Slider.SetValue(TCB -> T);
	C_Slider.SetValue(TCB -> C);
	B_Slider.SetValue(TCB -> B);
	//if (Object -> Prev == NULL) { Prev_Text.SetText("Prev:false"); } else { Prev_Text.SetText("Prev:true"); }
	//if (Object -> Next == NULL) { Next_Text.SetText("Next:false"); } else { Next_Text.SetText("Next:true"); }
}



void UI::Control::SplineSegment3D::T_Slider_CallBack_Func(float val)
{
	T_Text.SetText("T:" + std::to_string((float)val));
//	if (Object != NULL) { Object -> T = val; }
	if (TCB != NULL) { TCB -> T = val; }
}
void UI::Control::SplineSegment3D::C_Slider_CallBack_Func(float val)
{
	C_Text.SetText("C:" + std::to_string((float)val));
//	if (Object != NULL) { Object -> C = val; }
	if (TCB != NULL) { TCB -> T = val; }
}
void UI::Control::SplineSegment3D::B_Slider_CallBack_Func(float val)
{
	B_Text.SetText("B:" + std::to_string((float)val));
//	if (Object != NULL) { Object -> B = val; }
	if (TCB != NULL) { TCB -> T = val; }
}
void UI::Control::SplineSegment3D::Prev_Button_CallBack_Func(MouseButtonArgs params)
{
	if (params.Action == Action::Press)
	{
		/*if (Object -> Prev != NULL)
		{
			ChangeObject(Object -> Prev);
		}*/
	}
}
void UI::Control::SplineSegment3D::Next_Button_CallBack_Func(MouseButtonArgs params)
{
	if (params.Action == Action::Press)
	{
		/*if (Object -> Next != NULL)
		{
			ChangeObject(Object -> Next);
		}*/
	}
}
