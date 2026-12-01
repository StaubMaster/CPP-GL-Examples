#include "SceneObject/LightDirection.hpp"
#include "SceneObject/General/DisplayMode.hpp"

#include "Ray3D_Hit.hpp"

//#include "NewPolyHedra/DataType/TransScaleColor3D/ObjectData.hpp"
//#include "NewPolyHedra/PalletObjectData.hpp"
//#include "NewPolyHedra/PalletObjectManager.hpp"



TransScaleColor3D::DisplayObject * SceneObject_LightDirection::DisplayObject = nullptr;



SceneObject_LightDirection::~SceneObject_LightDirection()
{ }
SceneObject_LightDirection::SceneObject_LightDirection()
{
	Data.Scale = VectorF3(1.0f);
	Data.Color = ColorF4();
}



Trans3D SceneObject_LightDirection::GetTrans() const
{
	return Data.Trans;
}
void SceneObject_LightDirection::SetTrans(const Trans3D & trans)
{
	Data.Trans = trans;
}



void SceneObject_LightDirection::Update()
{ }



/*void SceneObject_LightDirection::ShowWire()
{
	_ShowWire = true;
}*/

void SceneObject_LightDirection::Display(const SceneObject_DisplayMode & mode)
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



RayHitF3Type<SceneObject*> SceneObject_LightDirection::FindHit(const RayF3 & ray) const
{
	return RayHitF3Type<SceneObject*>(RayHitObject(ray, *DisplayObject, Data), nullptr);
}
