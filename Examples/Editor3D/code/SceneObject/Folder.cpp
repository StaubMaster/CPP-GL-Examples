#include "SceneObject/Folder.hpp"
#include "SceneObject/General/DisplayMode.hpp"

#include "Ray3D_Hit.hpp"



SceneObject_Folder::SceneObject_Folder(Trans3D trans)
{
	Trans = trans;
}



Trans3D SceneObject_Folder::GetTrans() const
{
	return Trans;
}
void SceneObject_Folder::SetTrans(const Trans3D & trans)
{
	Trans = trans;
	// move Children in Data
}



void SceneObject_Folder::Update()
{
	Data.Update();
}



/*void SceneObject_Folder::ShowWire()
{
	//Data.ShowWire();
}*/

void SceneObject_Folder::Display(const SceneObject_DisplayMode & mode)
{
	Data.Display(mode);
	/*if (mode.Objects == SceneObject_DisplayMode::EObjects::Full)
	{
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
	Data.HideWire();*/
}



RayHitF3Type<SceneObject*> SceneObject_Folder::FindHit(const RayF3 & ray) const
{
	return Data.FindHit(ray);
	//return RayHitObject(ray, Data);
}
