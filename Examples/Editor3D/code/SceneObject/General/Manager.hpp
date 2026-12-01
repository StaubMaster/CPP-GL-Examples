#ifndef  SCENE_OBJECT_MANAGER_HPP
# define SCENE_OBJECT_MANAGER_HPP

# include "SceneObject/General/DisplayMode.hpp"
# include "SceneObject/General/Collection.hpp"

struct RayF3;

struct SceneObject;
struct SceneObject_Manager
{
	SceneObject_DisplayMode		DisplayMode;
	SceneObject_Collection		Collection;

	void	Clear();

	SceneObject *	Selected = nullptr;
	SceneObject *	Hovering = nullptr;

	void	HoveringFind(const RayF3 & ray);
	void	HoveringNone();

	void	SelectedRemove();

	void	SelectedRemove();

	void	Update();
	void	Display();

};

#endif