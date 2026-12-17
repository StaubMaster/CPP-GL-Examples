#include "Context.hpp"
#include "UnitToString.hpp"

#include "PolyHedra/Generate.hpp"

//
#include <iostream>
#include "OpenGL.hpp"
#include "Debug.hpp"

// ValueType
#include "ValueType/_Include.hpp"
//#include "ValueType/Interact/2D.hpp"
#include "ValueType/_Show.hpp"
#include "ValueType/Ray/Hit/F3Type.hpp"

//
#include "Graphics/Shader/Code.hpp"

// SceneObject
#include "SceneObject/.hpp"
#include "SceneObject/PolyHedraObject.hpp"
#include "SceneObject/LightAmbient.hpp"
#include "SceneObject/LightDirection.hpp"
#include "SceneObject/LightPoint.hpp"
#include "SceneObject/LightSpot.hpp"



// ++++ ToStringStream ++++
__attribute__((unused)) static void ToStringStream(const Container::Array<FileInfo> & files)
{
	std::cout << "[\n";
	for (unsigned int i = 0; i < files.Length(); i++)
	{
		std::cout << "  " << files[i] << '\n';
	}
	std::cout << "]\n";
}

#include "PolyHedra/Placement.hpp"
#include "PolyHedra/Arrangement.hpp"
__attribute__((unused)) static void ToStringStream(const PolyHedraPlacement & placement, std::string padding)
{
	std::cout << padding << "{ " << placement.File << " : " << placement.Trans << " }" << '\n';
}
__attribute__((unused)) static void ToStringStream(const PolyHedraArrangement & arrangement, std::string padding)
{
	std::cout << padding << "[\n";
	for (unsigned int i = 0; i < arrangement.Placements.Count(); i++)
	{
		ToStringStream(arrangement.Placements[i], padding + "  ");
	}
	for (unsigned int i = 0; i < arrangement.Children.Count(); i++)
	{
		ToStringStream(*arrangement.Children[i], padding + "  ");
	}
	std::cout << padding << "]\n";
}

#include "ValueType/_Show.hpp"
__attribute__((unused)) static void ToStringStream(const NewPolyHedra::BaseManager & manager)
{
	{
		const NewPolyHedra::BaseLogicalObjectManager & logical_manager = manager.LogicalManager();
		std::cout << "LogicalManager: " << logical_manager.Count() << '\n';
	}
	{
		const NewPolyHedra::BaseDisplayObjectManager & display_manager = manager.DisplayManager();
		std::cout << "DisplayManager: " << display_manager.Count() << '\n';
		std::cout << "DisplayManager Full: " << display_manager.InstancesFullCount() << '\n';
		std::cout << "DisplayManager Wire: " << display_manager.InstancesWireCount() << '\n';
	}
}
__attribute__((unused)) static void ToStringStream(const NewPolyHedra::Basic3D::Manager & manager)
{
	std::cout << "ObjectManagerBasic\n";
	ToStringStream((const NewPolyHedra::BaseManager &)manager);
	std::cout << '\n';
}
#include "Special/TransScaleColor3D/Display/Data.hpp"
__attribute__((unused)) static void ToStringStream(const TransScaleColor3D::Manager & manager)
{
	std::cout << "ObjectManagerBasic\n";
	ToStringStream((const NewPolyHedra::BaseManager &)manager);
	{
		for (unsigned int i = 0; i < manager.DisplayManager().Count(); i++)
		{
			const TransScaleColor3D::DisplayObject * display_object = manager.DisplayManager().Objects[i];
			std::cout << '[' << i << ']';
			std::cout << "Full[" << (display_object -> InstancesFullCount()) << "]\n";
			std::cout << "[\n";
			for (unsigned int j = 0; j < display_object -> InstancesFullCount(); j++)
			{
				const TransScaleColor3D::DisplayData & data = display_object -> InstancesFullData[j];
				std::cout << data.Trans.Data[0][0] << ' ';
				std::cout << data.Trans.Data[0][1] << ' ';
				std::cout << data.Trans.Data[0][2] << ' ';
				std::cout << data.Trans.Data[0][3] << '\n';
				std::cout << data.Trans.Data[1][0] << ' ';
				std::cout << data.Trans.Data[1][1] << ' ';
				std::cout << data.Trans.Data[1][2] << ' ';
				std::cout << data.Trans.Data[1][3] << '\n';
				std::cout << data.Trans.Data[2][0] << ' ';
				std::cout << data.Trans.Data[2][1] << ' ';
				std::cout << data.Trans.Data[2][2] << ' ';
				std::cout << data.Trans.Data[2][3] << '\n';
				std::cout << data.Trans.Data[3][0] << ' ';
				std::cout << data.Trans.Data[3][1] << ' ';
				std::cout << data.Trans.Data[3][2] << ' ';
				std::cout << data.Trans.Data[3][3] << '\n';
				std::cout << '\n';
			}
			std::cout << "]\n";
			std::cout << "Wire[" << (display_object -> InstancesWireCount()) << "]\n";
			std::cout << '\n';
		}
	}
	std::cout << '\n';
}

#include "Control/General/BaseText.hpp"
#include "Control/Controls/TextBox.hpp"
#include "Control/Controls/GroupBox.hpp"
#include "Control/Controls/Label.hpp"
/*__attribute__((unused)) static void Control_Tree_ToText(const UI::Control & control, std::string padding)
{
	std::cout << padding;
	std::cout << "{ ";
	{
		std::cout << "Type:";
		if (dynamic_cast<const UI::Control_::Button *>(&control) != nullptr) { std::cout << "Button"; }
		else if (dynamic_cast<const UI::Control_::GroupBox *>(&control) != nullptr) { std::cout << "GroupBox"; }
		else if (dynamic_cast<const UI::Control_::Label *>(&control) != nullptr) { std::cout << "Label"; }
		else if (dynamic_cast<const UI::Control_::TextBox *>(&control) != nullptr) { std::cout << "TextBox"; }
		else { std::cout << "Unknown"; }
		std::cout << ", ";
	}
	std::cout << "Vis:" << control.IsThisVisible();
	std::cout << ", ";
	{
		const UI::Control_::BaseText * text = dynamic_cast<const UI::Control_::BaseText *>(&control);
		if (text != nullptr)
		{
			std::cout << "Text:" << '"' << (text -> GetText()) << '"';
			std::cout << ", ";
		}
	}
	std::cout << "Children:";
	if (control.Children.Count() == 0)
	{
		std::cout << "[]";
	}
	else
	{
		std::cout << "[\n";
		for (unsigned int i = 0; i < control.Children.Count(); i++)
		{
			const UI::Control * c = control.Children[i];
			if (c == nullptr)
			{
				std::cout << padding << "  " << "null\n";
			}
			else
			{
				Control_Tree_ToText(*c, padding + "  ");
			}
		}
		std::cout << padding << "]";
	}
	std::cout << " }";
	std::cout << '\n';
}*/
template<typename Type>
__attribute__((unused)) static bool ToStringStream_Type(const UI::Control & obj, std::string str)
{
	if (dynamic_cast<const Type *>(&obj) != nullptr)
	{
		std::cout << str;
		return true;
	}
	return false;
}
#include "UI/PolyHedra/Basic3D/LogicalObject.hpp"
#include "UI/PolyHedra/Basic3D/DisplayObject.hpp"
#include "UI/PolyHedra/Pallet.hpp"
#include "UI/PolyHedra/PolyHedraEntry.hpp"

__attribute__((unused)) static const char * ANSI_Color_Clear  = "\e[m";
__attribute__((unused)) static const char * ANSI_Color_Name   = "\e[38;2;127;127;127m";
__attribute__((unused)) static const char * ANSI_Color_Value  = "\e[38;2;000;255;255m";
__attribute__((unused)) static const char * ANSI_Color_String = "\e[38;2;255;127;000m";

__attribute__((unused)) static void Control_Tree_ToText(const UI::Control & control, std::string padding)
{
	std::cout << padding;
	std::cout << "{ ";
	//std::cout << '\n';

	{
		//std::cout << padding << "  ";
		std::cout << ANSI_Color_Name << "Type:" << ANSI_Color_Value;
		if (false) { }
		else if (ToStringStream_Type<SceneObjectUI         >(control, "SceneObjectUI")  ) {}
		else if (ToStringStream_Type<UI::LogicalObject     >(control, "LogicalObject")  ) {}
		else if (ToStringStream_Type<UI::DisplayObject     >(control, "DisplayObject")  ) {}
		else if (ToStringStream_Type<UI::PolyHedraPallet   >(control, "PolyHedraPallet")) {}
		else if (ToStringStream_Type<UI::PolyHedraEntry    >(control, "PolyHedraEntry ")) {}
		else if (ToStringStream_Type<UI::NestedProperty    >(control, "NestedProperty") ) {}
		else if (ToStringStream_Type<UI::Control_::Button  >(control, "Button")         ) {}
		else if (ToStringStream_Type<UI::Control_::GroupBox>(control, "GroupBox")       ) {}
		else if (ToStringStream_Type<UI::Control_::Label   >(control, "Label")          ) {}
		else if (ToStringStream_Type<UI::Control_::TextBox >(control, "TextBox")        ) {}
		else { std::cout << "Unknown"; }
		std::cout << ANSI_Color_Clear;
		std::cout << ',';
		std::cout << ' ';
		//std::cout << '\n';
	}

	//std::cout << padding << "  " << "Vis:" << control.IsThisVisible() << ',' << '\n';
	//std::cout << padding << "  " << "Hovering:" << control.IsHovering() << ',' << '\n';
	std::cout << ANSI_Color_Name << "Vis:" << ANSI_Color_Value << control.IsThisVisible() << ANSI_Color_Clear << ',' << ' ';
	std::cout << ANSI_Color_Name << "Hovering:" << ANSI_Color_Value << control.IsHovering() << ANSI_Color_Clear << ',' << ' ';

	{
		const UI::Control_::BaseText * text = dynamic_cast<const UI::Control_::BaseText *>(&control);
		if (text != nullptr)
		{
			//std::cout << padding << "  ";
			std::cout << ANSI_Color_Name << "Text:" << ANSI_Color_String << '"' << (text -> GetText()) << '"' << ANSI_Color_Clear;
			std::cout << ',';
			std::cout << ' ';
			//std::cout << '\n';
		}
	}

	std::cout << ANSI_Color_Name << "StackSize:" << ANSI_Color_Value << control.StackSize << ANSI_Color_Clear << ',' << ' ';
	//std::cout << padding << "  " << "MetaBoxContent:" << control.MetaBoxContent() << ',' << '\n';
	//std::cout << padding << "  " << "BoxDisplay:" << control.BoxDisplay() << ',' << '\n';
	//std::cout << padding << "  " << "DistBoarder:" << control.BoxCulling() << ',' << '\n';
	//std::cout << padding << "  " << "BoxContent:" << control.BoxContent() << ',' << '\n';

	//std::cout << padding << "  ";
	std::cout << ANSI_Color_Name << "Children:" << ANSI_Color_Clear;
	if (control.Children.Count() == 0)
	{
		std::cout << "[]";
	}
	else
	{
		std::cout << "[\n";
		for (unsigned int i = 0; i < control.Children.Count(); i++)
		{
			const UI::Control * c = control.Children[i];
			if (c == nullptr)
			{
				//std::cout << padding << "  ";
				std::cout << "null";
				//std::cout << '\n';
			}
			else
			{
				Control_Tree_ToText(*c, padding + "  ");
			}
		}
		std::cout << padding;
		std::cout << "]";
	}
	//std::cout << ',';
	//std::cout << '\n';

	//std::cout << padding;
	std::cout << " }";
	std::cout << '\n';
}
// ---- ToStringStream ----



bool Light3DContext::IsHoveringControl() const
{
	//return (UIManager.Hovering() != nullptr && UIManager.Hovering() != &UIManager.Window);
	return (UIManager.Window.Hovering() != nullptr);
}



/* Light Indicators
	Ambient
	Direction
		Indicator should point in Direction
	Point
		Light Bulb
	Spot
		Stage Light
		make shorter
		make it ignore Lighting, like other Indicators
		put Lines that display the Cone
		Line to display Center of Cone
	change color of Indicators based on Color
		have a seperate Texture Material
		put other Color / Interpolate based on that other Material
*/
void Light3DContext::Light_Init()
{
	DirectoryInfo dir(MediaDirectory.Directory("YMT/Light"));
	SceneObject_LightDirection::DisplayObject = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedraGenerate::RegularHexaHedron()));
	SceneObject_LightSpot::DisplayObject      = &PolyHedra.GraphicsBasic.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("Stage_Light.polyhedra"))));
	SceneObject_LightAmbient::DisplayObject   = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("LightBulb.polyhedra"))));
	SceneObject_LightPoint::DisplayObject     = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("LightBulb.polyhedra"))));
}
void Light3DContext::Light_Free()
{
	LightManager.Clear();
}



void Light3DContext::UserChange_Init()
{
	DirectoryInfo dir(MediaDirectory.Directory("YMT/Meta/"));
	Change3D::VectorF3::MoveAxisX_DisplayObject     = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("MoveAxis/AxisX.polyhedra"))));
	Change3D::VectorF3::MoveAxisY_DisplayObject     = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("MoveAxis/AxisY.polyhedra"))));
	Change3D::VectorF3::MoveAxisZ_DisplayObject     = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("MoveAxis/AxisZ.polyhedra"))));
	Change3D::EulerAngle3D::SpinRingX_DisplayObject = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("SpinRing/RingX.polyhedra"))));
	Change3D::EulerAngle3D::SpinRingY_DisplayObject = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("SpinRing/RingY.polyhedra"))));
	Change3D::EulerAngle3D::SpinRingZ_DisplayObject = &PolyHedra.GraphicsTSC.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*PolyHedra.Manager.Take_Data(dir.File("SpinRing/RingZ.polyhedra"))));
}
void Light3DContext::UserChange_Free()
{
	UserChange.MakeNone();
}
void Light3DContext::UserChange_ChangeObject(const SceneObject * obj)
{
	if (obj != nullptr)
	{
		UserChange.IndicatorsShow();
		UserChange.Set(obj -> GetTrans());
	}
	else
	{
		UserChange.MakeNone();
		UserChange.IndicatorsHide();
	}
}



// UI List for changing PolyHedra Pallet
/*void Light3DContext::PolyHedraPalletChangeFunc(ClickArgs args)
{
	if (args.Action == Action::Press)
	{
		DoPolyHedraPalletChange = true;
		{
			UIPolyHedraPalletList.Show();
			UIPolyHedraPalletList.List.ItemsClear();
			UIPolyHedraPalletList.Object = nullptr;
			// use PolyHedraManager instead of PalletManager
			for (unsigned int i = 0; i < PolyHedra.GraphicsPallets.Pallets.Count(); i++)
			{
				NewPolyHedra::Pallet * pallet = PolyHedra.GraphicsPallets.Pallets[i];
				//UIPolyHedraPalletList.List.ItemNew(pallet -> Object -> File.Path.ToString(), pallet);
				//UIPolyHedraPalletList.List.ItemNew(pallet -> Object -> File.Path.Name(), pallet);
				//FIX: FILE NOW IN ENTRY
				(void)pallet;
			}
			//UIPolyHedraPalletList.UpdateStack();
		}
		//UIPolyHedraPalletList.Change(PolyHedraManager);
	}
}*/
/*void Light3DContext::PolyHedraPalletUpdate()
{
	if (DoPolyHedraPalletChange)
	{
		if (!UIPolyHedraPalletList.IsVisible())
		{
			SceneObject_PolyHedraObject * obj = dynamic_cast<SceneObject_PolyHedraObject*>(SceneObject_Manager.Selected);
			if (UIPolyHedraPalletList.Object != nullptr && obj != nullptr)
			{
				obj -> Data.DisplayObject = &PolyHedra.GraphicsBasic.TakeDisplayObject(*((NewPolyHedra::Pallet *)UIPolyHedraPalletList.Object));
			}
			DoPolyHedraPalletChange = false;
		}
	}
}*/



void Light3DContext::ToSceneObjects(const PolyHedraPlacement & placement)
{
	::PolyHedra * polyhedra = PolyHedra.Manager.Take_Data(placement.File);
	if (polyhedra == nullptr) { return; }
	NewPolyHedra::Pallet & pallet = PolyHedra.GraphicsPallets.Take(*polyhedra);
	NewPolyHedra::Basic3D::DisplayObject & display_obj = PolyHedra.GraphicsBasic.TakeDisplayObject(pallet);
	SceneObject_PolyHedraObject * obj = new SceneObject_PolyHedraObject(&display_obj, placement.Trans);
	SceneObject_Manager.Collection.Objects.Insert(obj);
}
void Light3DContext::ToSceneObjects(const PolyHedraArrangement & arrangement)
{
	for (unsigned int i = 0; i < arrangement.Placements.Count(); i++)
	{
		ToSceneObjects(arrangement.Placements[i]);
	}
	for (unsigned int i = 0; i < arrangement.Children.Count(); i++)
	{
		ToSceneObjects(*arrangement.Children[i]);
	}
}

#include "SceneObject/General/Parsing.hpp"
#include "FileParsing/TextCommand/ArgsStream.hpp"
void Light3DContext::SceneLoad(FileInfo file)
{
	PolyHedraArrangement arrangement;

	SceneParsingData parser(SceneObject_Manager, *this);
	parser.Arrangement = &arrangement;
	parser.ParseFile(file);

	//std::cout << "PolyHedraArrangement\n";
	//ToStringStream(arrangement, "");
	ToSceneObjects(arrangement);
}
void Light3DContext::SceneSave(FileInfo file)
{
	std::stringstream ss;
	file.SaveText(ss.str());
}

#include "PolyHedra/Entry.hpp"
void Light3DContext::SceneReMake()
{
	/*{
		TestSceneObject = new SceneObject_PolyHedraObject(&PolyHedra.GraphicsBasic.TakeDisplayObject(
			PolyHedra.GraphicsPallets.Take(
				*PolyHedra.Manager.Take_Data(
					MediaDirectory.File("YMT/Light/LightBulb.polyhedra")
				)
			)
		), Trans3D());
		UISceneObject.Change(TestSceneObject);
		return;
	}*/

	std::cout << "Scene ReMake ....\n";

	SceneObject_Manager.Clear();
	{
		for (unsigned int i = 0; i < PolyHedra.Manager.Entrys.Count(); i++)
		{
			PolyHedraEntry * entry = PolyHedra.Manager.Entrys[i];
			delete entry -> Data;
			delete entry;
		}
		PolyHedra.Manager.Entrys.Clear();
		Light_Free();
		UserChange_Free();
	}
	{
		Light_Init();
		UserChange_Init();
	}

	std::cout << "ArgumentFiles:\n";
	ToStringStream(ArgumentFiles);

	for (unsigned int i = 0; i < ArgumentFiles.Length(); i++)
	{
		const FileInfo & file = ArgumentFiles[i];
		std::string type = file.Extension();
		if (type == ".scene")
		{
			SceneLoad(file);
		}
		if (type == ".polyhedra") { }
	}

	std::cout << "Scene ReMake done\n";

	//PolyHedra.Manager.ToInfo(std::cout);
	//StringHelp::Test();
}



Light3DContext::Light3DContext(const Container::Array<FileInfo> & files)
	: ContextBase()
	, ArgumentFiles(files)
	, MultiformLayout()
	//, MultiformDisplaySize("DisplaySize")
	, NewUniform_DisplaySize("DisplaySize")
	//, ViewMultiformMatrix("View")
	//, ViewMultiformDepth("Depth")
	//, ViewMultiformFOV("FOV")
	, NewUniform_ViewMatrix("View")
	, NewUniform_ViewDepth("Depth")
	, NewUniform_ViewFOV("FOV")
{
	MediaDirectory = DirectoryInfo("../../media/"); // Set Media Directory with MakeFile Macro ?

	PolyHedra.GraphicsManager.PalletManager = &PolyHedra.GraphicsPallets;
	PolyHedra.GraphicsManager.BaseManagers.Insert(&PolyHedra.GraphicsBasic);
	PolyHedra.GraphicsManager.BaseManagers.Insert(&PolyHedra.GraphicsTSC);
	PolyHedra.GraphicsManager.BaseManagers.Insert(&PolyHedra.GraphicsUI);

	UIManager.Window.ChildInsert(UISceneObject);
	//UIManager.Window.ChildInsert(UIPolyHedraPalletList);

	SceneObject_Manager.DisplayMode.Indicators = SceneObject_DisplayMode::EIndicators::Show;
	SceneObject_Manager.DisplayMode.Objects = SceneObject_DisplayMode::EObjects::Full;

	LightManager.Binding = 3;

	//MultiformLayout.Register(MultiformDisplaySize);
	//MultiformLayout.Register(ViewMultiformMatrix);
	//MultiformLayout.Register(ViewMultiformDepth);
	//MultiformLayout.Register(ViewMultiformFOV);
	//MultiformLayout.Register(LightManager.Multiform);
	
	NewUniform_Layout.Register(NewUniform_DisplaySize);
	NewUniform_Layout.Register(NewUniform_ViewMatrix);
	NewUniform_Layout.Register(NewUniform_ViewDepth);
	NewUniform_Layout.Register(NewUniform_ViewFOV);
	NewUniform_Layout.Register(LightManager.Uniform);
}



// NewPolyHedra ChangeMedia
#include "NewPolyHedra/Init/Basic3D.hpp"
#include "NewPolyHedra/Init/TransScaleColor3D.hpp"
#include "NewPolyHedra/UserInterface/Init.hpp"

void Light3DContext::GraphicsMediaInit()
{
	std::cout << "Light3DContext::ChangeMedia ....\n";

	// MultiformLayout.Clear()

	      NewPolyHedra::Basic3D::ChangeMedia(MediaDirectory, MultiformLayout, PolyHedra.GraphicsBasic.DisplayManager());
	          TransScaleColor3D::ChangeMedia(MediaDirectory, MultiformLayout, PolyHedra.GraphicsTSC.DisplayManager());
	NewPolyHedra::UserInterface::ChangeMedia(MediaDirectory, MultiformLayout, PolyHedra.GraphicsUI.DisplayManager());

	UIManager.ChangeMedia(MediaDirectory, window.glfw_window);
	Container::Array<Uniform::Layout*> layouts({
		&UIManager.ControlManager.ShaderLayout,
		&UIManager.TextManager.ShaderLayout,
		&UIManager.GraphManager.ShaderLayout,
	});
	MultiformLayout.Register(layouts);

	std::cout << "Light3DContext::ChangeMedia done\n";
}

void Light3DContext::GraphicsCreate()
{
	std::cout << "Light3DContext::GraphicsCreate ....\n";

	UIManager.GraphicsCreate();

	LightManager.GraphicsCreate();

	PolyHedra.GraphicsManager.GraphicsCreate();

	std::cout << "Light3DContext::GraphicsCreate done\n";
}
void Light3DContext::GraphicsDelete()
{
	std::cout << "Light3DContext::GraphicsDelete ....\n";

	UIManager.GraphicsDelete();

	LightManager.GraphicsDelete();

	PolyHedra.GraphicsManager.GraphicsDelete();

	std::cout << "Light3DContext::GraphicsDelete done\n";
}

void Light3DContext::GraphicsInit()
{
	std::cout << "Light3DContext::GraphicsInit ....\n";

	UIManager.GraphicsInit();

	Container::Array<Shader::Base *> shaders({
		&PolyHedra.GraphicsBasic.DisplayManager().ShaderFull,
		&PolyHedra.GraphicsBasic.DisplayManager().ShaderWire,
		&PolyHedra.GraphicsTSC.DisplayManager().ShaderFull,
		&PolyHedra.GraphicsTSC.DisplayManager().ShaderWire,
		&PolyHedra.GraphicsUI.DisplayManager().ShaderFull,
		&PolyHedra.GraphicsUI.DisplayManager().ShaderWire,
		&UIManager.ControlManager.Shader,
		&UIManager.TextManager.Shader,
		&UIManager.GraphManager.Shader,
	});

	for (unsigned int i = 0; i < shaders.Length(); i++)
	{
		Shader::Base * shader = shaders[i];
		NewUniform_Layout.Register(*shader, shader -> NewLayout);
	}
	NewUniform_Layout.LogInfo();

	std::cout << "Light3DContext::GraphicsInit done\n";
}

#include "Light/BufferData.hpp"

// GraphicsMake()
// does it fill Containers to be put into Buffers
// or
// does it put Data into Buffers so you only need to Draw
// ?
// the second is bad, since it would require binding the buffer twice
void Light3DContext::GraphicsMake()
{
	// Uniforms

	//ViewMultiformMatrix.Assign(View.Matrix);
	NewUniform_ViewMatrix.Assign(View.Matrix);

	// Instances

	PolyHedra.GraphicsManager.InstancesClear();
	PolyHedra.GraphicsManager.InstancesMake();

	SceneObject_Manager.Display();

	UserChange.IndicatorsUpdate(View, window.Size);
	UserChange.IndicatorsDisplay();

	//ToStringStream(ObjectManagerBasic);
	//ToStringStream(ObjectManagerTSC);
	//std::cout << '\n';

	UIManager.GraphicsClear();
	UIManager.GraphicsMake();
	UIManager.GraphicsDone();
}
void Light3DContext::GraphicsDraw()
{
	VertexArray::Base::BindNone();
	LightManager.GraphicsBind();

	// Draw

	GL::Enable(GL::Capability::DepthTest);
	GL::Enable(GL::Capability::CullFace);
	PolyHedra.GraphicsBasic.GraphicsDrawFull();
	PolyHedra.GraphicsBasic.GraphicsDrawWire();

	GL::Clear(GL::ClearMask::DepthBufferBit);
	PolyHedra.GraphicsTSC.GraphicsDrawFull();
	PolyHedra.GraphicsTSC.GraphicsDrawWire();

	GL::Clear(GL::ClearMask::DepthBufferBit);
	GL::Disable(GL::Capability::DepthTest);
	GL::Disable(GL::Capability::CullFace);
	UIManager.GraphicsDraw();

	GL::Clear(GL::ClearMask::DepthBufferBit);
	GL::Enable(GL::Capability::DepthTest);
	GL::Enable(GL::Capability::CullFace);
	PolyHedra.GraphicsUI.GraphicsDrawFull();
	PolyHedra.GraphicsUI.GraphicsDrawWire();
}



__attribute__((unused)) static void PolyHedraDrawBasic(PolyHedra & polyhedra, const Trans3D & trans)
{
	NewPolyHedra::Basic3D::Object obj;
	obj.Create(*NewPolyHedra::PalletManager::sTake(polyhedra));
	obj.Data().Trans = trans;
	obj.ShowWire();
}

static PolyHedra * GridX = nullptr;
static PolyHedra * GridY = nullptr;
static PolyHedra * GridZ = nullptr;
__attribute__((unused)) static void GridMake()
{
		int n = 10;
		int scales_n = 3;
		float scales_v[scales_n] =
		{
			1.0f,
			0.1f,
			10.0f,
		};

		GridX = new ::PolyHedra();
		GridY = new ::PolyHedra();
		GridZ = new ::PolyHedra();

		unsigned int idx0;
		unsigned int idx1;
		for (int i = -n; i <= +n; i++)
		{
			for (int scales_i = 0; scales_i < scales_n; scales_i++)
			{
				float s = scales_v[scales_i];

				idx0 = GridX -> Flesh.Corners.Count(); GridX -> Flesh.Insert_Corn(VectorF3(0, -n, i) * s);
				idx1 = GridX -> Flesh.Corners.Count(); GridX -> Flesh.Insert_Corn(VectorF3(0, +n, i) * s);
				GridX -> Flesh.Edges.Insert(PolyHedraFlesh::Edge(idx0, idx1));

				idx0 = GridX -> Flesh.Corners.Count(); GridX -> Flesh.Insert_Corn(VectorF3(0, i, -n) * s);
				idx1 = GridX -> Flesh.Corners.Count(); GridX -> Flesh.Insert_Corn(VectorF3(0, i, +n) * s);
				GridX -> Flesh.Edges.Insert(PolyHedraFlesh::Edge(idx0, idx1));
			}

			for (int scales_i = 0; scales_i < scales_n; scales_i++)
			{
				float s = scales_v[scales_i];

				idx0 = GridY -> Flesh.Corners.Count(); GridY -> Flesh.Insert_Corn(VectorF3(i, 0, -n) * s);
				idx1 = GridY -> Flesh.Corners.Count(); GridY -> Flesh.Insert_Corn(VectorF3(i, 0, +n) * s);
				GridY -> Flesh.Edges.Insert(PolyHedraFlesh::Edge(idx0, idx1));

				idx0 = GridY -> Flesh.Corners.Count(); GridY -> Flesh.Insert_Corn(VectorF3(-n, 0, i) * s);
				idx1 = GridY -> Flesh.Corners.Count(); GridY -> Flesh.Insert_Corn(VectorF3(+n, 0, i) * s);
				GridY -> Flesh.Edges.Insert(PolyHedraFlesh::Edge(idx0, idx1));
			}

			for (int scales_i = 0; scales_i < scales_n; scales_i++)
			{
				float s = scales_v[scales_i];

				idx0 = GridZ -> Flesh.Corners.Count(); GridZ -> Flesh.Insert_Corn(VectorF3(i, -n, 0) * s);
				idx1 = GridZ -> Flesh.Corners.Count(); GridZ -> Flesh.Insert_Corn(VectorF3(i, +n, 0) * s);
				GridZ -> Flesh.Edges.Insert(PolyHedraFlesh::Edge(idx0, idx1));

				idx0 = GridZ -> Flesh.Corners.Count(); GridZ -> Flesh.Insert_Corn(VectorF3(-n, i, 0) * s);
				idx1 = GridZ -> Flesh.Corners.Count(); GridZ -> Flesh.Insert_Corn(VectorF3(+n, i, 0) * s);
				GridZ -> Flesh.Edges.Insert(PolyHedraFlesh::Edge(idx0, idx1));
			}
		}
}
__attribute__((unused)) static void GridDraw()
{
	PolyHedraDrawBasic(*GridX, Trans3D());
	PolyHedraDrawBasic(*GridY, Trans3D());
	PolyHedraDrawBasic(*GridZ, Trans3D());
}

void Light3DContext::Make()
{
	MultiformLayout.LogInfo();

	std::cout << "Light3DContext::Make() ....\n";

	window.DefaultColor = ColorF4(0.1f, 0.1f, 0.1f);

	{
		View.Trans = Trans3D();
		View.Depth = ::Depth(
			DepthFactors(0.1f, 400.0f),
			RangeF(0.0f, 1.0f),
			window.DefaultColor
		);
		View.FOV = Angle::Degrees(90);

		//ViewMultiformDepth.Assign(View.Depth);
		//ViewMultiformFOV.Assign(View.FOV);
		NewUniform_ViewDepth.Assign(View.Depth);
		NewUniform_ViewFOV.Assign(View.FOV);
	}

	GridMake();

	SceneReMake();

	UISceneObject.Hide();
	//UIPolyHedraPalletList.Hide();

	//UISceneObject.PolyHedraObject.PalletChange.ClickFunc.Assign(this, &Light3DContext::PolyHedraPalletChangeFunc);

	Shader::Base::BindNone();
	LightManager.GraphicsInit();

	std::cout << "Light3DContext::Make() done\n";
}

void Light3DContext::Init()
{
	GraphicsMediaInit();

	std::cout << "Light3DContext::Init() ....\n";

	GraphicsCreate();

	GraphicsInit();

	std::cout << "Light3DContext::Init() done\n";

	Make();
}
void Light3DContext::Free()
{
	std::cout << "Light3DContext::Free() ....\n";

	GraphicsDelete();

	std::cout << "Light3DContext::Free() done\n";
}



void Light3DContext::User(FrameTime frame_time)
{
	if (window.KeyBoardManager[Keys::Tab].State == State::Press) { window.MouseManager.CursorModeToggle(); }

	if (window.MouseManager.CursorModeIsLocked())
	{
		float speed = 20;
		if (window.KeyBoardManager[Keys::LeftControl].State == State::Down)
		{
			speed *= 10;
		}
		float sensitivity = 0.05f;
		Trans3D trans = window.MoveSpinFromKeysCursor();
		trans.Position *= speed;
		trans.Rotation *= View.FOV.ToRadians() * sensitivity;
		trans.Position *= frame_time.Delta;
		trans.Rotation *= frame_time.Delta;
		View.ChangeAbsoluteFlatY(trans);
	}

	if (!window.MouseManager.CursorModeIsLocked())
	{
		View.RayUpdate(window.MouseManager.CursorPosition().ToNormalRel(window.Size));
	}
	else
	{
		View.RayUpdate(VectorF2(0, 0));
	}

	//View.Offset.Z = 16;
	View.MatrixUpdate();



	UIManager.UpdateMouse(window.MouseManager.CursorPosition());
	UIManager.Update();

	if (window[Keys::Enter] == State::Press)
	{
		if (UISceneObject.IsVisible())
		{ UISceneObject.Hide(); }
		else
		{ UISceneObject.Show(); }
	}

	if (window[Keys::Delete] == State::Press)
	{
		SceneObject_Manager.SelectedRemove();
		UserChange_ChangeObject(SceneObject_Manager.Selected);
	}

	/*if (window[Keys::Insert] == State::Press)
	{
		NewPolyHedra::Basic3D::DisplayObject * manager = &PolyHedra.GraphicsBasic.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*Cube));
		Collection.Objects.Insert(new SceneObject_PolyHedraObject(manager, Trans3D()));
	}*/

	if (window[Keys::D1] == State::Press) { SceneObject_Manager.DisplayMode.ObjectsCycle(); }
	if (window[Keys::D2] == State::Press) { SceneObject_Manager.DisplayMode.IndicatorsCycle(); }

	if (window[Keys::F5] == State::Press)
	{
		SceneReMake();
	}



	// Hovering

	if (!IsHoveringControl())
	{
		if (!UserChange.IsSelected()) // check this inside UserChange ?
		{
			UserChange.IndicatorsFind(View.Ray);
		}
	}
	else
	{
		if (!UserChange.IsSelected())
		{
			UserChange.MakeNone();
		}
	}

	if (!IsHoveringControl() && UserChange.IsNone())
	{
		SceneObject_Manager.HoveringFind(View.Ray);
	}
	else
	{
		SceneObject_Manager.HoveringNone();
	}



	// Selecting

	if (!IsHoveringControl())
	{
		//if (UserChange.IsHovering())
		{
			if (window[MouseButtons::MouseL].IsPress()) { UserChange.MakeL(); }
			if (window[MouseButtons::MouseR].IsPress()) { UserChange.MakeR(); }
		}
	}
	if (UserChange.IsSelected())
	{
		if (window[Keys::Escape] == State::Press)
		{
			UserChange.MakeNone();
			if (SceneObject_Manager.Selected != nullptr) // UserChange should never be active without a selected Object
			{
				SceneObject_Manager.Selected -> SetTrans(UserChange.Get());
				UISceneObject.Syncronize();
			}
		}
		// check for IsL and IsR ?
		if (window[MouseButtons::MouseL].IsRelease()) { UserChange.MakeDone(); }
		if (window[MouseButtons::MouseR].IsRelease()) { UserChange.MakeDone(); }
	}

	if (!IsHoveringControl() && UserChange.IsNone())
	{
		if (window[MouseButtons::MouseL].IsPress())
		{
			SceneObject_Manager.Selected = SceneObject_Manager.Hovering;
			UserChange_ChangeObject(SceneObject_Manager.Selected);
			UISceneObject.Change(SceneObject_Manager.Selected);
			UISceneObject.Syncronize();
		}
	}



	// Changing

	if (!IsHoveringControl())
	{
		if (UserChange.IsSelected()) // check this inside UserChange ?
		{
			UserChange.Update(View.Ray);
			if (SceneObject_Manager.Selected != nullptr) // UserChange should never be active without a selected Object
			{
				SceneObject_Manager.Selected -> SetTrans(UserChange.Get());
				std::cout << "UISceneObject.Syncronize()\n";
				UISceneObject.Syncronize();
			}
		}
	}



	// if Object is Selected
	// then Indicator Hovering / Selection should wait until next Frame (when Press is already gone)
	// should Selection wait a Frame from from Hovering ?
}



// View Projection stuff
#include "NewPolyHedra/UserInterface/Object.hpp"
static unsigned int DisplayTestIndex = 0;
static PolyHedra * Cube = PolyHedraGenerate::RegularHexaHedron();
__attribute__((unused)) static void DisplayTest(const DisplaySize & display_size, const View3D & view, PolyHedra & polyHedra, const Trans3D & trans)
{
	NewPolyHedra::UserInterface::Object obj(polyHedra);
	obj.Data().Size = VectorF2(20, 20);
	obj.Data().Scale = 1.0f;

	float s = 1.0f / (view.FOV / 2.0f).Tan();

	VectorF3 pos = trans.Position;
	pos = view.Trans.reverse(pos);

	pos.X = pos.X * s;
	pos.Y = pos.Y * s;

	VectorF3 pos3 = pos;

	pos3.X = pos3.X * display_size.Ratio.Value.X;
	pos3.Y = pos3.Y * display_size.Ratio.Value.Y;

	pos3.X = pos3.X / pos3.Z;
	pos3.Y = pos3.Y / pos3.Z;
	pos3.Z = 1.0f;

	VectorF2 pos2 = VectorF2(+pos3.X, -pos3.Y);
	pos2 = ((pos2 + 1.0f) / 2.0f);
	pos2 = pos2 * display_size.Buffer.Full;

	obj.Data().Pos = pos2;

	EulerAngle3D rot;
	rot = EulerAngle3D::PointToZ(pos);
	rot = rot * -0.5f; // why ?

	rot = rot.reverse(view.Trans.Rotation.reverse());
	rot = rot.reverse(trans.Rotation);

	obj.Data().Rot = rot;
}
__attribute__((unused)) static void DisplayTest(Light3DContext & content)
{
	if (content.window[Keys::PageUp  ] == State::Press) { DisplayTestIndex++; std::cout << "DisplayTestIndex:" << DisplayTestIndex << '\n'; }
	if (content.window[Keys::PageDown] == State::Press) { DisplayTestIndex--; std::cout << "DisplayTestIndex:" << DisplayTestIndex << '\n'; }
	{
		static Trans3D trans(VectorF3(0, 0, 0), EulerAngle3D::Degrees(60, 15, 30));
		//trans.Rotation.Y2 += Angle::Degrees(15) * frame_time.Delta;
		//trans.Rotation.X1 += Angle::Degrees(20) * frame_time.Delta;
		//trans.Rotation.Z0 += Angle::Degrees(25) * frame_time.Delta;
		TransScaleColor3D::Object obj(*Cube);
		obj.Data().Trans = trans;
		obj.Data().Scale = 8;
		obj.ShowWire();
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(-8, -8, -8))));
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(+8, -8, -8))));
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(-8, +8, -8))));
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(+8, +8, -8))));
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(-8, -8, +8))));
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(+8, -8, +8))));
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(-8, +8, +8))));
		DisplayTest(content.window.Size, content.View, *Cube, trans.forward(Trans3D(VectorF3(+8, +8, +8))));
	}
}



void Light3DContext::Frame(FrameTime frame_time)
{
	User(frame_time);
 
	//PolyHedraPalletUpdate();
	SceneObject_Manager.Update();

	//DisplayTest(*this);
	GridDraw();

	if (window[Keys::Menu] == State::Press) { Control_Tree_ToText(UISceneObject, ""); }

	GraphicsMake();
	GraphicsDraw();
	PolyHedra.GraphicsManager.CleanObjects();
}

void Light3DContext::Resize(DisplaySize display_size)
{
	//MultiformDisplaySize.Assign(display_size);
	NewUniform_DisplaySize.Assign(display_size);
	UIManager.Resize(display_size);
}



void Light3DContext::MouseMove(MoveArgs args)		{ UIManager.MouseMove(args); }
void Light3DContext::MouseClick(ClickArgs args)		{ UIManager.MouseClick(args); }
void Light3DContext::MouseScroll(ScrollArgs args)	{ UIManager.MouseScroll(args); }
void Light3DContext::MouseDrag(DragArgs args)		{ UIManager.MouseDrag(args); }

void Light3DContext::KeyBoardKey(KeyArgs args)		{ UIManager.KeyBoardKey(args); }
void Light3DContext::KeyBoardText(TextArgs args)	{ UIManager.KeyBoardText(args); }
