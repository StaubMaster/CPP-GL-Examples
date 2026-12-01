#include "SceneObject/General/Manager.hpp"



void SceneObject_Manager::Clear()
{
	Selected = nullptr;
	Hovering = nullptr;
	Collection.Clear();
}



void SceneObject_Manager::HoveringFind(const RayF3 & ray)
{
	Hovering = Collection.FindHit(ray).Data;
}
void SceneObject_Manager::HoveringNone()
{
	Hovering = nullptr;
}

void SceneObject_Manager::SelectedRemove()
{
	Collection.Remove(Selected);
	if (Hovering == Selected)
	{
		Hovering = nullptr;
	}
	Selected = nullptr;
}



void SceneObject_Manager::Update()
{
	Collection.Update();
}
void SceneObject_Manager::Display()
{
	DisplayMode.Selected = Selected;
	Collection.Display(DisplayMode);
}
