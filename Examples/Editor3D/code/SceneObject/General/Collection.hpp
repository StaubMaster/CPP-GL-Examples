#ifndef  SCENE_OBJECT_COLLECTION_HPP
# define SCENE_OBJECT_COLLECTION_HPP

# include "Generics/Container/Binary.hpp"

# include "ValueType/Ray/Hit/F3Type.hpp"

struct SceneObject;
struct SceneObject_DisplayMode;
struct SceneObject_Collection
{
	Container::Binary<SceneObject *>		Objects;

	unsigned int	FindIndex(const SceneObject * obj) const;

	void	Clear();
	void	Remove(const SceneObject * obj);

	void	Update();
	void	Display(const SceneObject_DisplayMode & mode);

	RayHitF3Type<SceneObject *>		FindHit(const RayF3 & ray) const;
};

#endif