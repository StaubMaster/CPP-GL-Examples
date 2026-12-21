#ifndef  EDITOR_3D_CONTEXT_HPP
# define EDITOR_3D_CONTEXT_HPP

# include "Window.hpp"

# include "DirectoryInfo.hpp"

// Layout
//# include "Layout/Uniform/Light3D.hpp"
//# include "Layout/Multiform/Light3D.hpp"
//# include "Layout/Multiform/View3D.hpp"

// Multiform
# include "Graphics/Multiform/General/Layout.hpp"
# include "Graphics/Multiform/DisplaySize.hpp"
# include "Graphics/Multiform/Matrix4x4.hpp"
# include "Graphics/Multiform/Depth.hpp"
# include "Graphics/Multiform/Angle.hpp"

// NewUniform
# include "Graphics/NewUniform/General/Layout.hpp"
# include "Graphics/NewUniform/General/LocationLayout.hpp"
# include "Graphics/NewUniform/DisplaySize.hpp"
# include "Graphics/NewUniform/Matrix4x4.hpp"
# include "Graphics/NewUniform/Depth.hpp"
# include "Graphics/NewUniform/Angle.hpp"

//
# include "Light/Manager.hpp"

// PolyHedra
# include "PolyHedra/.hpp"

// Containers
# include "Generics/Container/Array.hpp"
# include "Generics/Container/Binary.hpp"

// FileManager
# include "FileInfo.hpp"
# include "Image.hpp"

// Hit
# include "Ray3D_Hit.hpp"

// UserInterface
# include "UIManager.hpp"
# include "UI/ListForm.hpp"

// SceneObject
# include "SceneObject/.hpp"
# include "SceneObject/General/DisplayMode.hpp"
# include "SceneObject/General/Collection.hpp"
# include "SceneObject/General/Manager.hpp"
# include "UI/SceneObject.hpp"

// Change3D
# include "Change3D/VectorF3.hpp"
# include "Change3D/EulerAngle3D.hpp"
# include "Change3D/Trans3D.hpp"

// PolyHedra
//# include "PolyHedra/Manager.hpp"

// NewPolyHedra
//# include "NewPolyHedra/Manager.hpp"

# include "NewPolyHedra/Pallet/.hpp"
//# include "NewPolyHedra/Pallet/Manager.hpp"

//# include "Special/Basic3D/Manager.hpp"
# include "Special/Basic3D/Object.hpp"

//# include "Special/TransScaleColor3D/Manager.hpp"
# include "Special/TransScaleColor3D/Object.hpp"

//# include "NewPolyHedra/UserInterface/Manager.hpp"

/* Display
	no Light
	turn off Meta stuff
*/

/* UI
	View
		Trans ?
		FOV
*/

/* Hierarchy
*/

struct PolyHedraPlacement;
struct PolyHedraArrangement;

// Stuff
# include "PolyHedraStuff.hpp"
# include "ViewStuff.hpp"

/* PolyHedra Hierarchy Objects
	sometimes, I want a DisplayObject, based on a File
	to get the DisplayObject, you need to pass down stuff throught several Managers
	DisplayObjectObject
	{
		PalletObject
		{
			PolyHedraObject
			{
				File
				PolyHedra * = null
			}
			Pallet * = null
		}
		DisplayObject * = null
	}
	PolyHedraObject.Update()
	{
		if (PolyHedra == null)
		{
			PolyHedra = PolyHedraManager.Take(File)
		}
	}
	PalletObject.Update()
	{
		if (Pallet == null)
		{
			PolyHedraObject.Update()
			Pallet = PalletManager.Take(PolyHedraObject)
		}
	}
	DisplayObjectObject.Update()
	{
		if (DisplayObject == null)
		{
			PalletObject.Update()
			DisplayObject = DisplayObjectManager.Take(PalletObject)
		}
	}
*/
/* Container::ObjectManager
	stores Pointers to Objects
	return smart referances to Objects
	only the Manager should allocate and delete Objects
*/

// having everything in one object like this is bad
// split into smaller objects
/* User struct
	that holds a referance to the MouseManager and KeyBoardManager
	pass that to functions that need to check for UserInput
*/
/* FrameData struct
	Time
	User
*/
struct Editor3DContext
{
::Window &					Window;
DirectoryInfo				MediaDirectory;
Container::Array<FileInfo>	ArgumentFiles;

ColorF4		ClearColor;

Multiform::Layout		MultiformLayout;
NewUniform::Layout		NewUniform_Layout;

//Multiform::DisplaySize	MultiformDisplaySize;
NewUniform::DisplaySize		NewUniform_DisplaySize;

::ViewStuff			View;
::PolyHedraStuff	PolyHedra;

::LightManager	LightManager;



UI::Manager			UIManager;
SceneObjectUI		UISceneObject;
bool	IsHoveringControl() const; // this should be in UIManager



// User Change
Change3D::Trans3D	UserChange;
/* allow seperation
	it is sometimes annoying to have so much stuff in one place
	press a button to Cycle UserChange: Position / Rotation / Scale
*/
/* Center Indicator
	Position should have another Indicator in the middle
	to move the Object along a Plane perpendicular to ViewRay
*/
void	UserChange_ChangeObject(const SceneObject * obj);



//ListForm	UIPolyHedraPalletList;
//bool		DoPolyHedraPalletChange = false;
//void		PolyHedraPalletChangeFunc(MouseButtonArgs args);
//void		PolyHedraPalletUpdate();



::SceneObject_Manager		SceneObject_Manager;

void	ToSceneObject_PolyHedra(const FileInfo & file, const Trans3D & trans);

void	ToSceneObjects(PolyHedraStuff & polyhedra_stuff, const PolyHedraPlacement & placement);
void	ToSceneObjects(PolyHedraStuff & polyhedra_stuff, const PolyHedraArrangement & arrangement);

void	SceneLoad(FileInfo file);
void	SceneSave(FileInfo file);

void	SceneReMake();



Editor3DContext(::Window & window, ::CursorManager & cursor, const Container::Array<FileInfo> & files);



void	GraphicsMedia();
void	GraphicsCreate();
void	GraphicsDelete();
void	GraphicsInit();

void	GraphicsMake();
void	GraphicsDraw();



void	Make();
void	Init();
void	Free();

void	User(FrameData frame_data);
void	Frame(FrameData frame_data);

void	ResizeFunc(DisplaySize display_size);

void	KeyFunc(KeyArgs args);
void	TextFunc(TextArgs args);
void	MouseButtonFunc(MouseButtonArgs args);
void	MouseMoveFunc(MouseMoveArgs args);
void	MouseDragFunc(MouseDragArgs args);
void	ScrollFunc(ScrollArgs args);
};

#endif