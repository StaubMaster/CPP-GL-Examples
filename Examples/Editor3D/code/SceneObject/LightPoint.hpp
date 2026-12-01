#ifndef  SCENE_OBJECT_LIGHT_POINT_HPP
# define SCENE_OBJECT_LIGHT_POINT_HPP

# include "SceneObject/.hpp"
# include "ValueType/Light/Point.hpp"

# include "Special/TransScaleColor3D/Display/Object.hpp"
# include "Special/TransScaleColor3D/Logical/Data.hpp"

struct SceneObject_DisplayMode;
struct SceneObject_LightPoint : public SceneObject
{
	LightPoint *	Light;

	static	TransScaleColor3D::DisplayObject *		DisplayObject;
			TransScaleColor3D::LogicalData			Data;

	~SceneObject_LightPoint();
	SceneObject_LightPoint();

	Trans3D		GetTrans() const override;
	void		SetTrans(const Trans3D & trans) override;

	void	Update() override;

	//bool	_ShowWire = false;
	//void	ShowWire() override;

	void	Display(const SceneObject_DisplayMode & mode) override;

	RayHitF3Type<SceneObject*>	FindHit(const RayF3 & ray) const override;
};

#endif