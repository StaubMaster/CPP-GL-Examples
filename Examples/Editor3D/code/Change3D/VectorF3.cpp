#include "Change3D/VectorF3.hpp"

#include "Special/TransScaleColor3D/Display/ObjectManager.hpp"
#include "NewPolyHedra/Pallet/Manager.hpp"

#include "Ray3D_Hit.hpp"
#include "ValueType/Ray/Hit/F3Type.hpp"
#include "ValueType/Interact/3D.hpp"
#include "ValueType/NormalPlaneF3.hpp"

#include "DirectoryInfo.hpp"



bool Change3D::VectorF3::IndicatorsIsVisible() const	{ return IsVisible; }
void Change3D::VectorF3::IndicatorsShow()				{ IsVisible = true; }
void Change3D::VectorF3::IndicatorsHide()				{ IsVisible = false; }

TransScaleColor3D::DisplayObject * Change3D::VectorF3::MoveAxisX_DisplayObject = nullptr;
TransScaleColor3D::DisplayObject * Change3D::VectorF3::MoveAxisY_DisplayObject = nullptr;
TransScaleColor3D::DisplayObject * Change3D::VectorF3::MoveAxisZ_DisplayObject = nullptr;
void Change3D::VectorF3::IndicatorsDisplay()
{
	if (IndicatorsIsVisible())
	{
		MoveAxisX_DisplayObject -> InstancesFullPut(MoveAxisX_Data);
		MoveAxisY_DisplayObject -> InstancesFullPut(MoveAxisY_Data);
		MoveAxisZ_DisplayObject -> InstancesFullPut(MoveAxisZ_Data);
	}
}

void Change3D::VectorF3::IndicatorsUpdateColor()
{
	if (Type != EType::None)
	{
		MoveAxisX_Data.Color = ColorF4(0.5f, 0.5f, 0.5f);
		MoveAxisY_Data.Color = ColorF4(0.5f, 0.5f, 0.5f);
		MoveAxisZ_Data.Color = ColorF4(0.5f, 0.5f, 0.5f);

		switch (Type)
		{
			case EType::Hovering_MoveAxisX: MoveAxisX_Data.Color = ColorF4(1, 0, 0); break;
			case EType::Hovering_MoveAxisY: MoveAxisY_Data.Color = ColorF4(0, 1, 0); break;
			case EType::Hovering_MoveAxisZ: MoveAxisZ_Data.Color = ColorF4(0, 0, 1); break;
			default: break;
		}
	}
	else
	{
		MoveAxisX_Data.Color = ColorF4(1, 0, 0);
		MoveAxisY_Data.Color = ColorF4(0, 1, 0);
		MoveAxisZ_Data.Color = ColorF4(0, 0, 1);
	}
}
void Change3D::VectorF3::IndicatorsUpdateScale(float scale)
{
	MoveAxisX_Data.Scale = scale;
	MoveAxisY_Data.Scale = scale;
	MoveAxisZ_Data.Scale = scale;
}
void Change3D::VectorF3::IndicatorsUpdateTrans()
{
	MoveAxisX_Data.Trans.Position = Change;
	MoveAxisY_Data.Trans.Position = Change;
	MoveAxisZ_Data.Trans.Position = Change;
}

#include "ValueType/View/3D.hpp"
#include "Display/DisplayPosition.hpp"
/*static VectorF3 Project(
	VectorF3 pos,
	const Trans3D & trans,
	const View3D & view,
	const DisplaySize & display_size,
	float scale
)
{
	pos = trans.forward(pos);
	pos = view.Trans.reverse(pos);

	float s = 1.0f / (view.FOV * 0.5).Tan();

	float w = pos.Z;

	pos.X = pos.X * s;
	pos.Y = pos.Y * s;
	pos.Z = pos.Z;

	pos.X = pos.X * display_size.Ratio.Value.X;
	pos.Y = pos.Y * display_size.Ratio.Value.Y;

	pos = pos / w;

	pos.X = pos.X * (display_size.Buffer.Half.X / scale);
	pos.Y = pos.Y * (display_size.Buffer.Half.Y / scale);

	return pos;
}*/

void Change3D::VectorF3::IndicatorsUpdate(const View3D & view, const DisplaySize & display_size)
{
	float scale = (view.Trans.Position - Change).length() * 0.25f;
	IndicatorsUpdateScale(scale);

	(void)display_size;
	/* Indicator Scale
		scale currently depends on distance
			Indicators are larger at the Boarder of Display, and smaller in Middle
		should have constant size on Display
	*/
}

RayHitF3 Change3D::VectorF3::IndicatorsFind(const RayF3 & ray)
{
	if (!IndicatorsIsVisible()) { return RayHitF3(); }
	if (IsSelected()) { return RayHitF3(); }

	RayHitF3Type<EType> hit(EType::None);

	hit.Consider(RayHitObject(ray, *MoveAxisX_DisplayObject, MoveAxisX_Data), EType::Hovering_MoveAxisX);
	hit.Consider(RayHitObject(ray, *MoveAxisY_DisplayObject, MoveAxisY_Data), EType::Hovering_MoveAxisY);
	hit.Consider(RayHitObject(ray, *MoveAxisZ_DisplayObject, MoveAxisZ_Data), EType::Hovering_MoveAxisZ);

	if (hit.Is())
	{
		Offset = Origin - hit.Pos();
		MakeType(hit.Data);
	}
	else
	{
		MakeNone();
	}

	return hit;
}



bool Change3D::VectorF3::IsNone() const
{
	switch (Type)
	{
		case EType::None: return true;
		case EType::Other: return true;
		default: return false;
	}
}
bool Change3D::VectorF3::IsHovering() const
{
	switch (Type)
	{
		case EType::Hovering_MoveAxisX: return true;
		case EType::Hovering_MoveAxisY: return true;
		case EType::Hovering_MoveAxisZ: return true;
		default: return false;
	}
}
bool Change3D::VectorF3::IsSelected() const
{
	switch (Type)
	{
		case EType::Selected_LineX: return true;
		case EType::Selected_LineY: return true;
		case EType::Selected_LineZ: return true;
		case EType::Selected_PlaneX: return true;
		case EType::Selected_PlaneY: return true;
		case EType::Selected_PlaneZ: return true;
		default: return false;
	}
}

void Change3D::VectorF3::MakeType(EType type)
{
	Type = type;
	Change = Origin;
	IndicatorsUpdateColor();
	IndicatorsUpdateTrans();
}

void Change3D::VectorF3::MakeNone()
{
	Offset = ::VectorF3();
	MakeType(EType::None);
}
void Change3D::VectorF3::MakeOther()
{
	Offset = ::VectorF3();
	MakeType(EType::Other);
}
void Change3D::VectorF3::MakeDone()
{
	Origin = Change;
	Offset = ::VectorF3();
	MakeType(EType::None);
}

void Change3D::VectorF3::MakeL()
{
	switch (Type)
	{
		case EType::Hovering_MoveAxisX: MakeType(EType::Selected_LineX); break;
		case EType::Hovering_MoveAxisY: MakeType(EType::Selected_LineY); break;
		case EType::Hovering_MoveAxisZ: MakeType(EType::Selected_LineZ); break;
		default: MakeNone(); return;
	}
}
void Change3D::VectorF3::MakeR()
{
	switch (Type)
	{
		case EType::Hovering_MoveAxisX: MakeType(EType::Selected_PlaneX); break;
		case EType::Hovering_MoveAxisY: MakeType(EType::Selected_PlaneY); break;
		case EType::Hovering_MoveAxisZ: MakeType(EType::Selected_PlaneZ); break;
		default: MakeNone(); return;
	}
}



const ::VectorF3 & Change3D::VectorF3::Get() const
{
	return Change;
}
void Change3D::VectorF3::Set(const ::VectorF3 & val)
{
	Origin = val;
	Change = Origin;
	IndicatorsUpdateTrans();
}

Change3D::VectorF3 & Change3D::VectorF3::operator=(const ::VectorF3 & val)
{
	Set(val);
	return *this;
}
Change3D::VectorF3::operator ::VectorF3() const
{
	return Get();
}

::VectorF3 Change3D::VectorF3::CalculateAxis(const RayF3 & ray, const ::VectorF3 & axis) const
{
	RayF3 axis_ray(Origin - Offset, axis);
	RayHitF3 axis_hit;
	RayHitF3 hit;
	Interact3D::Skew(ray, hit, axis_ray, axis_hit);
	if (hit.Interval < 0.0f) { return Origin; }
	return (axis_hit.Pos() + Offset);
}
::VectorF3 Change3D::VectorF3::CalculatePlane(const RayF3 & ray, const ::VectorF3 & axis) const
{
	RayHitF3 hit = Interact3D::Plane(ray, NormalPlaneF3(Origin - Offset, axis));
	if (!hit.Is()) { return Origin; }
	return (hit.Pos() + Offset);
}
::VectorF3 Change3D::VectorF3::Calculate(const RayF3 & ray) const
{
	switch (Type)
	{
		case EType::Selected_LineX:  return CalculateAxis( ray, ::VectorF3(1, 0, 0));
		case EType::Selected_LineY:  return CalculateAxis( ray, ::VectorF3(0, 1, 0));
		case EType::Selected_LineZ:  return CalculateAxis( ray, ::VectorF3(0, 0, 1));
		case EType::Selected_PlaneX: return CalculatePlane(ray, ::VectorF3(1, 0, 0));
		case EType::Selected_PlaneY: return CalculatePlane(ray, ::VectorF3(0, 1, 0));
		case EType::Selected_PlaneZ: return CalculatePlane(ray, ::VectorF3(0, 0, 1));
		default: return Origin;
	}
}

void Change3D::VectorF3::Update(const RayF3 & ray)
{
	Change = Calculate(ray);
	Change = Change.round(0.1f);
	IndicatorsUpdateTrans();
}
