#ifndef  SCENE_OBJECT_HPP
# define SCENE_OBJECT_HPP

# include "ValueType/Trans/3D.hpp"

# include "ValueType/Ray/Hit/F3Type.hpp"

struct PolyHedraManager;

struct SceneObject_DisplayMode;
struct SceneObject
{
	virtual ~SceneObject() = default;
	SceneObject() = default;

	virtual Trans3D		GetTrans() const = 0;
	virtual void		SetTrans(const Trans3D & trans) = 0;
	// to these with (Trans3D &)

	virtual void	Update() = 0;

	virtual void	Display(const SceneObject_DisplayMode & mode) = 0;

	virtual RayHitF3Type<SceneObject*>	FindHit(const RayF3 & ray) const = 0;
};

#endif