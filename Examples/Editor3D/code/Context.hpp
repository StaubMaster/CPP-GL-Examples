#ifndef  LIGHT_3D_CONTEXT_HPP
# define LIGHT_3D_CONTEXT_HPP

# include "ContextBase.hpp"

// Layout
# include "Layout/Uniform/Light3D.hpp"
# include "Layout/Multiform/Light3D.hpp"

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

// having everything in one object like this is bad
// split into smaller objects
/* User struct
	that holds a referance to the MouseManager and KeyBoardManager
	pass that to functions that need to check for UserInput
*/
struct Light3DContext : public ContextBase
{
Container::Array<FileInfo>	ArgumentFiles;

// put ViewRay and ViewMatrix in View ?
// put View update code in View too ?
// that code refers to Window, but View is in ValueType. just move it
// also that code uses View as the movement Object
// other code uses View as just the View : what does this mean ?
// NoisePlane has a seperate BoxEntity which synclonizes with View
// View can also exist with no BoxEntity so the seperations is still needed



View3D		View;
//RayF3		ViewRay;
//Matrix4x4	ViewMatrix;



::PolyHedraManager		PolyHedraManager;

NewPolyHedra::Manager					NewPolyHedraManager;
NewPolyHedra::PalletManager				NewPolyHedraPalletManager;
NewPolyHedra::Basic3D::Manager			NewPolyHedraManagerBasic;
TransScaleColor3D::Manager				NewPolyHedraManagerTSC;
NewPolyHedra::UserInterface::Manager	NewPolyHedraManagerUI;



LayoutMultiformLight3D	LayoutMultiform;



UI::Manager			UIManager;
SceneObjectUI		UISceneObject;
bool	IsHoveringControl() const; // this should be in UIManager



// Light
static GL::BlockBinding		LightBinding;
::LightManager				LightManager;
Buffer::Uniform				LightBuffer;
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

void	GraphicsMake();
void	GraphicsDraw();



void	Make();
void	Init() override;
void	Free() override;

void	User(FrameTime frame_time);

void	ViewFunc();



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