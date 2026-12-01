#include "SceneObject/LightSpot.hpp"
#include "SceneObject/General/DisplayMode.hpp"

#include "Ray3D_Hit.hpp"



NewPolyHedra::Basic3D::DisplayObject * SceneObject_LightSpot::DisplayObject = nullptr;



SceneObject_LightSpot::~SceneObject_LightSpot()
{ }
SceneObject_LightSpot::SceneObject_LightSpot()
{ }



Trans3D SceneObject_LightSpot::GetTrans() const
{
	return Data.Trans;
}
void SceneObject_LightSpot::SetTrans(const Trans3D & trans)
{
	Data.Trans = trans;
	if (Light != nullptr)
	{
		Light -> Pos = trans.Position;
		Light -> Dir = trans.Rotation.forward(VectorF3(0, 0, 1));
	}
}



void SceneObject_LightSpot::Update()
{
	if (Light != nullptr)
	{
		Data.Trans.Position = Light -> Pos;
		Data.Trans.Rotation = EulerAngle3D::PointToZ(Light -> Dir);
	}
}



/*void SceneObject_LightSpot::ShowWire()
{
	_ShowWire = true;
}*/

void SceneObject_LightSpot::Display(const SceneObject_DisplayMode & mode)
{
	if (mode.Indicators == SceneObject_DisplayMode::EIndicators::Show)
	{
		DisplayObject -> InstancesFullPut(Data);
		//if (_ShowWire)
		if (mode.Selected == this)
		{
			DisplayObject -> InstancesWirePut(Data);
		}
	}
	//_ShowWire = false;
}



RayHitF3Type<SceneObject*> SceneObject_LightSpot::FindHit(const RayF3 & ray) const
{
	return RayHitF3Type<SceneObject*>(RayHitObject(ray, *DisplayObject, Data), nullptr);
}
