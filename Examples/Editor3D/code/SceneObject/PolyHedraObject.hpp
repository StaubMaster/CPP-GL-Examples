#ifndef  SCENE_OBJECT_POLYHEDRA_OBJECT_HPP
# define SCENE_OBJECT_POLYHEDRA_OBJECT_HPP

# include "SceneObject/.hpp"

# include "Special/Basic3D/Logical/Object.hpp"
# include "Special/Basic3D/Logical/Data.hpp"

# include "Special/Basic3D/Display/Object.hpp"
# include "Special/Basic3D/Display/Data.hpp"

struct SceneObject_DisplayMode;
struct SceneObject_PolyHedraObject : public SceneObject
{
	NewPolyHedra::Basic3D::LogicalObject	Data; // make this a Pointer, like the other Scene Objects

	~SceneObject_PolyHedraObject() = default;
	SceneObject_PolyHedraObject() = default;

	SceneObject_PolyHedraObject(NewPolyHedra::Basic3D::DisplayObject * display, Trans3D trans);

	Trans3D		GetTrans() const override;
	void		SetTrans(const Trans3D & trans) override;

	void	Update() override;

	//void	ShowWire() override;

	void	Display(const SceneObject_DisplayMode & mode) override;

	RayHitF3Type<SceneObject*>	FindHit(const RayF3 & ray) const override;
};

#endif