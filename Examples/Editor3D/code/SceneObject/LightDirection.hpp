#ifndef  SCENE_OBJECT_LIGHT_DIRECTION_HPP
# define SCENE_OBJECT_LIGHT_DIRECTION_HPP

# include "SceneObject/.hpp"
# include "ValueType/Light/Direction.hpp"

# include "Special/TransScaleColor3D/Display/Object.hpp"
# include "Special/TransScaleColor3D/Logical/Data.hpp"

struct SceneObject_DisplayMode;
struct SceneObject_LightDirection : public SceneObject
{
	LightDirection *	Light;

	static	TransScaleColor3D::DisplayObject *		DisplayObject;
			TransScaleColor3D::LogicalData			Data;

	~SceneObject_LightDirection();
	SceneObject_LightDirection();

	Trans3D		GetTrans() const override;
	void		SetTrans(const Trans3D & trans) override;

	void	Update() override;

	//bool	_ShowWire = false;
	//void	ShowWire() override;

	void	Display(const SceneObject_DisplayMode & mode) override;

	RayHitF3Type<SceneObject*>	FindHit(const RayF3 & ray) const override;
};

#endif