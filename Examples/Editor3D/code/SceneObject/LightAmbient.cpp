#include "SceneObject/LightAmbient.hpp"
#include "SceneObject/General/DisplayMode.hpp"

#include "Ray3D_Hit.hpp"

//#include "NewPolyHedra/DataType/TransScaleColor3D/ObjectData.hpp"
//#include "NewPolyHedra/PalletObjectData.hpp"
//#include "NewPolyHedra/PalletObjectManager.hpp"



TransScaleColor3D::DisplayObject * SceneObject_LightAmbient::DisplayObject = nullptr;



SceneObject_LightAmbient::~SceneObject_LightAmbient()
{ }
SceneObject_LightAmbient::SceneObject_LightAmbient()
{
	Data.Scale = VectorF3(1.0f);
	Data.Color = ColorF4();
}



Trans3D SceneObject_LightAmbient::GetTrans() const
{
	return Data.Trans;
}
void SceneObject_LightAmbient::SetTrans(const Trans3D & trans)
{
	Data.Trans = trans;
}



void SceneObject_LightAmbient::Update()
{ }



/*void SceneObject_LightAmbient::ShowWire()
{
	_ShowWire = true;
}*/

void SceneObject_LightAmbient::Display(const SceneObject_DisplayMode & mode)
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



RayHitF3Type<SceneObject*> SceneObject_LightAmbient::FindHit(const RayF3 & ray) const
{
	return RayHitF3Type<SceneObject*>(RayHitObject(ray, *DisplayObject, Data), nullptr);
}
