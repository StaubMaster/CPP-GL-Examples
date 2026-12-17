#ifndef  LIGHT_3D_CONTEXT_HPP
# define LIGHT_3D_CONTEXT_HPP

# include "ContextBase.hpp"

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
# include "PolyHedra/Manager.hpp"

// NewPolyHedra
# include "NewPolyHedra/Manager.hpp"

# include "NewPolyHedra/Pallet/.hpp"
# include "NewPolyHedra/Pallet/Manager.hpp"

# include "Special/Basic3D/Manager.hpp"
# include "Special/Basic3D/Object.hpp"

# include "Special/TransScaleColor3D/Manager.hpp"
# include "Special/TransScaleColor3D/Object.hpp"

# include "NewPolyHedra/UserInterface/Manager.hpp"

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

# include "View/3D.hpp"

struct PolyHedraStuff
{
::PolyHedraManager		Manager;

NewPolyHedra::Manager					GraphicsManager;
NewPolyHedra::PalletManager				GraphicsPallets;
NewPolyHedra::Basic3D::Manager			GraphicsBasic;
TransScaleColor3D::Manager				GraphicsTSC;
NewPolyHedra::UserInterface::Manager	GraphicsUI;

//set Pointers in Constructor
//handle Drawing here ?
//  Controls get Drawn in between
//  that should be handled with Depth ?
//  maybe make a Graphics Base Pointer List
//  call Draw functions in order
//Basic and TSC are currently the same except for Shader
//  allow Optional Index for which Shader should be used ?
//  all the Shader does is turn off Light
//    Attribute for LightFactor, 1 means regular Lighting, 0 means no Lighting (so fullbright) ?
//      this should be part of the Skin
//
};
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
struct Light3DContext : public ContextBase // rename to Editor3DContext
{
Container::Array<FileInfo>	ArgumentFiles;

::PolyHedraStuff	PolyHedra;

Multiform::Layout		MultiformLayout;

NewUniform::Layout			NewUniform_Layout;

//Multiform::DisplaySize	MultiformDisplaySize;
NewUniform::DisplaySize		NewUniform_DisplaySize;

View3D	View;
//Multiform::Matrix4x4	ViewMultiformMatrix;
//Multiform::Depth		ViewMultiformDepth;
//Multiform::Angle		ViewMultiformFOV;
NewUniform::Matrix4x4	NewUniform_ViewMatrix;
NewUniform::Depth		NewUniform_ViewDepth;
NewUniform::Angle		NewUniform_ViewFOV;



UI::Manager			UIManager;
SceneObjectUI		UISceneObject;
bool	IsHoveringControl() const; // this should be in UIManager



// Light
::LightManager	LightManager;
void	Light_Init();
void	Light_Free();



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

void	UserChange_Init();
void	UserChange_Free();
void	UserChange_ChangeObject(const SceneObject * obj);



//ListForm	UIPolyHedraPalletList;
//bool		DoPolyHedraPalletChange = false;
//void		PolyHedraPalletChangeFunc(ClickArgs args);
//void		PolyHedraPalletUpdate();



::SceneObject_Manager		SceneObject_Manager;

void	ToSceneObject_PolyHedra(const FileInfo & file, const Trans3D & trans);

void	ToSceneObjects(const PolyHedraPlacement & placement);
void	ToSceneObjects(const PolyHedraArrangement & arrangement);

void	SceneLoad(FileInfo file);
void	SceneSave(FileInfo file);

void	SceneReMake();



Light3DContext(const Container::Array<FileInfo> & files);



void	GraphicsMediaInit();

void	GraphicsCreate();
void	GraphicsDelete();
void	GraphicsInit();

void	GraphicsMake();
void	GraphicsDraw();



void	Make();
void	Init() override;
void	Free() override;

void	User(FrameTime frame_time);



void	Frame(FrameTime frame_time) override;

void	Resize(DisplaySize display_size) override;

void	MouseMove(MoveArgs args) override;
void	MouseClick(ClickArgs args) override;
void	MouseScroll(ScrollArgs args) override;
void	MouseDrag(DragArgs args) override;
void	KeyBoardKey(KeyArgs args) override;
void	KeyBoardText(TextArgs args) override;
};

#endif