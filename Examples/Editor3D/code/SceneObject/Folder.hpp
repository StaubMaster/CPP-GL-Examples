#ifndef  SCENE_OBJECT_FOLDER_HPP
# define SCENE_OBJECT_FOLDER_HPP

# include "SceneObject/.hpp"
# include "SceneObject/General/Collection.hpp"

# include "ValueType/Trans/3D.hpp"

struct SceneObject_DisplayMode;
struct SceneObject_Folder : public SceneObject
{
	Trans3D		Trans;

	SceneObject_Collection		Data;

	~SceneObject_Folder() = default;
	SceneObject_Folder() = default;

	SceneObject_Folder(Trans3D trans);

	Trans3D		GetTrans() const override;
	void		SetTrans(const Trans3D & trans) override;

	void	Update() override;

	//void	ShowWire() override;

	void	Display(const SceneObject_DisplayMode & mode) override;

	RayHitF3Type<SceneObject *>	FindHit(const RayF3 & ray) const override;
};

#endif