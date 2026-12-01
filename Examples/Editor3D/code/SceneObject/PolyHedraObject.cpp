#include "SceneObject/PolyHedraObject.hpp"
#include "SceneObject/General/DisplayMode.hpp"

#include "Ray3D_Hit.hpp"



SceneObject_PolyHedraObject::SceneObject_PolyHedraObject(NewPolyHedra::Basic3D::DisplayObject * display, Trans3D trans)
{
	Data.DisplayObject = display;
	Data.Data.Trans = trans;
}



Trans3D SceneObject_PolyHedraObject::GetTrans() const
{
	return Data.Data.Trans;
}
void SceneObject_PolyHedraObject::SetTrans(const Trans3D & trans)
{
	Data.Data.Trans = trans;
}



void SceneObject_PolyHedraObject::Update()
{ }



/*void SceneObject_PolyHedraObject::ShowWire()
{
	Data.ShowWire();
}*/

void SceneObject_PolyHedraObject::Display(const SceneObject_DisplayMode & mode)
{
	if (mode.Objects == SceneObject_DisplayMode::EObjects::Full)
	{
		if (mode.Selected == this)
		{
			Data.ShowWire();
		}
		else
		{
			Data.HideWire();
		}
		Data.InstancePut();
	}
	else if (mode.Objects == SceneObject_DisplayMode::EObjects::Wire)
	{
		bool full = Data.VisibleFull();
		bool wire = Data.VisibleWire();

		Data.HideFull();
		Data.ShowWire();
		Data.InstancePut();

		if (full) { Data.ShowFull(); }
		if (!wire) { Data.HideWire(); }
	}
	Data.HideWire();
}



RayHitF3Type<SceneObject*> SceneObject_PolyHedraObject::FindHit(const RayF3 & ray) const
{
	return RayHitF3Type<SceneObject*>(RayHitObject(ray, Data), nullptr);
}
