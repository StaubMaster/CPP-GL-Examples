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



GL::BlockBinding Light3DContext::LightBinding = 3;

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
	SceneObject_LightDirection::DisplayObject = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraGenerate::RegularHexaHedron()));
	SceneObject_LightSpot::DisplayObject      = &NewPolyHedraManagerBasic.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("Stage_Light.polyhedra"))));
	SceneObject_LightAmbient::DisplayObject   = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("LightBulb.polyhedra"))));
	SceneObject_LightPoint::DisplayObject     = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("LightBulb.polyhedra"))));
}
void Light3DContext::Light_Free()
{
	LightManager.Clear();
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
void Light3DContext::UserChange_Init()
{
	DirectoryInfo dir(MediaDirectory.Directory("YMT/Meta/"));
	Change3D::VectorF3::MoveAxisX_DisplayObject     = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("MoveAxis/AxisX.polyhedra"))));
	Change3D::VectorF3::MoveAxisY_DisplayObject     = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("MoveAxis/AxisY.polyhedra"))));
	Change3D::VectorF3::MoveAxisZ_DisplayObject     = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("MoveAxis/AxisZ.polyhedra"))));
	Change3D::EulerAngle3D::SpinRingX_DisplayObject = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("SpinRing/RingX.polyhedra"))));
	Change3D::EulerAngle3D::SpinRingY_DisplayObject = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("SpinRing/RingY.polyhedra"))));
	Change3D::EulerAngle3D::SpinRingZ_DisplayObject = &NewPolyHedraManagerTSC.TakeDisplayObject(NewPolyHedraPalletManager.Take(*PolyHedraManager.Take_Data(dir.File("SpinRing/RingZ.polyhedra"))));
}
void Light3DContext::UserChange_Free()
{
	UserChange.MakeNone();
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
			for (unsigned int i = 0; i < NewPolyHedraPalletManager.Pallets.Count(); i++)
			{
				NewPolyHedra::Pallet * pallet = NewPolyHedraPalletManager.Pallets[i];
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
				obj -> Data.DisplayObject = &NewPolyHedraManagerBasic.TakeDisplayObject(*((NewPolyHedra::Pallet *)UIPolyHedraPalletList.Object));
			}
			DoPolyHedraPalletChange = false;
		}
	}
}*/



void Light3DContext::ToSceneObjects(const PolyHedraPlacement & placement)
{
	PolyHedra * polyhedra = PolyHedraManager.Take_Data(placement.File);
	if (polyhedra == nullptr) { return; }
	NewPolyHedra::Pallet & pallet = NewPolyHedraPalletManager.Take(*polyhedra);
	NewPolyHedra::Basic3D::DisplayObject & display_obj = NewPolyHedraManagerBasic.TakeDisplayObject(pallet);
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

//static SceneObject * TestSceneObject = nullptr;
//#include "FileParsing/StringHelp/.hpp"
#include "PolyHedra/Entry.hpp"
void Light3DContext::SceneReMake()
{
	/*{
		TestSceneObject = new SceneObject_PolyHedraObject(&NewPolyHedraManagerBasic.TakeDisplayObject(
			NewPolyHedraPalletManager.Take(
				*PolyHedraManager.Take_Data(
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
		for (unsigned int i = 0; i < PolyHedraManager.Entrys.Count(); i++)
		{
			PolyHedraEntry * entry = PolyHedraManager.Entrys[i];
			delete entry -> Data;
			delete entry;
		}
		PolyHedraManager.Entrys.Clear();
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

	//PolyHedraManager.ToInfo(std::cout);
	//StringHelp::Test();
}



Light3DContext::Light3DContext(const Container::Array<FileInfo> & files)
	: ContextBase()
	, ArgumentFiles(files)
	, LightBuffer(GL::BufferDataUsage::StreamDraw)
{
	MediaDirectory = DirectoryInfo("../../media/"); // Set Media Directory with MakeFile Macro ?

	NewPolyHedraManager.PalletManager = &NewPolyHedraPalletManager;
	NewPolyHedraManager.BaseManagers.Insert(&NewPolyHedraManagerBasic);
	NewPolyHedraManager.BaseManagers.Insert(&NewPolyHedraManagerTSC);
	NewPolyHedraManager.BaseManagers.Insert(&NewPolyHedraManagerUI);

	UIManager.Window.ChildInsert(UISceneObject);
	//UIManager.Window.ChildInsert(UIPolyHedraPalletList);

	SceneObject_Manager.DisplayMode.Indicators = SceneObject_DisplayMode::EIndicators::Show;
	SceneObject_Manager.DisplayMode.Objects = SceneObject_DisplayMode::EObjects::Full;
}



// NewPolyHedra ChangeMedia
#include "NewPolyHedra/Init/Basic3D.hpp"
#include "NewPolyHedra/Init/TransScaleColor3D.hpp"
#include "NewPolyHedra/UserInterface/Init.hpp"

//#include "Special/TransScaleColor3D/Display/Object.hpp"
//#include "UI/PolyHedra/PolyHedraEntry.hpp"

void Light3DContext::GraphicsMediaInit()
{
	std::cout << "Light3DContext::ChangeMedia ....\n";

	// MultiformLayout.Clear()

	NewPolyHedra::Basic3D::ChangeMedia(MediaDirectory, LayoutMultiform, NewPolyHedraManagerBasic.DisplayManager());
	TransScaleColor3D::ChangeMedia(MediaDirectory, LayoutMultiform, NewPolyHedraManagerTSC.DisplayManager());
	NewPolyHedra::UserInterface::ChangeMedia(MediaDirectory, LayoutMultiform, NewPolyHedraManagerUI.DisplayManager());

	UIManager.ChangeMedia(MediaDirectory, window.glfw_window);
	Container::Array<Uniform::Layout*> layouts({
		&UIManager.ControlManager.ShaderLayout,
		&UIManager.TextManager.ShaderLayout,
		&UIManager.GraphManager.ShaderLayout,
	});
	LayoutMultiform.Find(layouts);

	std::cout << "Light3DContext::ChangeMedia done\n";
}

void Light3DContext::GraphicsCreate()
{
	std::cout << "Light3DContext::GraphicsCreate ....\n";

	UIManager.GraphicsCreate();

	LightBuffer.Create();

	NewPolyHedraManager.GraphicsCreate();

	std::cout << "Light3DContext::GraphicsCreate done\n";
}
void Light3DContext::GraphicsDelete()
{
	std::cout << "Light3DContext::GraphicsDelete ....\n";

	UIManager.GraphicsDelete();

	LightBuffer.Delete();

	NewPolyHedraManager.GraphicsDelete();

	std::cout << "Light3DContext::GraphicsDelete done\n";
}

#include "Light/BufferData.hpp"

void Light3DContext::GraphicsMake()
{
	// Uniforms

	LayoutMultiform.View.ChangeData(Matrix4x4::TransformReverse(View.Trans));

	VertexArray::Base::BindNone();
	LightBuffer.DataFull(Container::Void(LightManager.ToBufferData()));

	// Instances

	NewPolyHedraManager.InstancesClear();
	NewPolyHedraManager.InstancesMake();

	SceneObject_Manager.Display();

	UserChange.IndicatorsUpdate(View, window.Size);
	UserChange.IndicatorsDisplay();

	//ToStringStream(ObjectManagerBasic);
	//ToStringStream(ObjectManagerTSC);
	//std::cout << '\n';
}
void Light3DContext::GraphicsDraw()
{
	// Draw

	GL::Enable(GL::Capability::DepthTest);
	GL::Enable(GL::Capability::CullFace);

	NewPolyHedraManagerBasic.GraphicsDrawFull();
	NewPolyHedraManagerBasic.GraphicsDrawWire();

	GL::Clear(GL::ClearMask::DepthBufferBit);

	NewPolyHedraManagerTSC.GraphicsDrawFull();
	NewPolyHedraManagerTSC.GraphicsDrawWire();

	GL::Clear(GL::ClearMask::DepthBufferBit);
	GL::Disable(GL::Capability::DepthTest);
	GL::Disable(GL::Capability::CullFace);

	UIManager.GraphicsClear();
	UIManager.GraphicsMake();
	UIManager.GraphicsDone();
	UIManager.GraphicsDraw();

	GL::Clear(GL::ClearMask::DepthBufferBit);
	GL::Enable(GL::Capability::DepthTest);
	GL::Enable(GL::Capability::CullFace);

	NewPolyHedraManagerUI.GraphicsDrawFull();
	NewPolyHedraManagerUI.GraphicsDrawWire();
}



void Light3DContext::Make()
{
	std::cout << "Light3DContext::Make() ....\n";

	//window.DefaultColor = ColorF4(1.0f, 1.0f, 1.0f);
	window.DefaultColor = ColorF4(0.1f, 0.1f, 0.1f);

	View = View3D::Default();
	// Color and Depth Values should be gotten from .scene
	// maybe ViewPosition too
	// but the Editor should not have DepthRange ?
	View.Depth.Color = window.DefaultColor;
	View.Depth.Factors.SetFar(400);
	View.Depth.Range.SetMax(1.0f);
	View.Depth.Range.SetMin(0.0f);
	//View.Depth.Factors.SetFar(5000);
//	View.Trans = Trans3D(VectorF3(0, 64, -2), EulerAngle3D());
//	View.Trans = Trans3D(VectorF3(0, 430, -24), EulerAngle3D());
	View.Trans = Trans3D(VectorF3(0, 0, -24), EulerAngle3D());

	LayoutMultiform.Depth.ChangeData(View.Depth);
	LayoutMultiform.FOV.ChangeData(View.FOV);

	SceneReMake();

	UISceneObject.Hide();
	//UIPolyHedraPalletList.Hide();

	//UISceneObject.PolyHedraObject.PalletChange.ClickFunc.Assign(this, &Light3DContext::PolyHedraPalletChangeFunc);

	Shader::Base::BindNone();
	LightBuffer.BindBase(LightBinding);

	LayoutMultiform.Lights.ChangeData(LightBinding);

	std::cout << "Light3DContext::Make() done\n";
}

void Light3DContext::Init()
{
	GraphicsMediaInit();

	std::cout << "Light3DContext::Init() ....\n";

	GraphicsCreate();

	UIManager.GraphicsInit();

	std::cout << "Light3DContext::Init() done\n";

	Make();
}
void Light3DContext::Free()
{
	std::cout << "Light3DContext::Free() ....\n";

	GraphicsDelete();

	std::cout << "Light3DContext::Free() done\n";
}



// Scrolling to change move Speed
// View Distance from View Center ?
void Light3DContext::User(FrameTime frame_time)
{
	if (window.KeyBoardManager[Keys::Tab].State == State::Press) { window.MouseManager.CursorModeToggle(); }
	if (window.MouseManager.CursorModeIsLocked())
	{
		Trans3D trans = window.MoveSpinFromKeysCursor();

		trans.Position *= 20;
		if (window.KeyBoardManager[Keys::LeftControl].State == State::Down) { trans.Position *= 10; }
		trans.Rotation *= View.FOV.ToRadians() * 0.05f;

		trans.Position *= frame_time.Delta;
		trans.Rotation *= frame_time.Delta;

		View.ChangeAbsoluteFlatY(trans);
	}
	// update ViewRay here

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
		NewPolyHedra::Basic3D::DisplayObject * manager = &NewPolyHedraManagerBasic.TakeDisplayObject(NewPolyHedraPalletManager.Take(*Cube));
		Collection.Objects.Insert(new SceneObject_PolyHedraObject(manager, Trans3D()));
	}*/

	if (window[Keys::D1] == State::Press) { SceneObject_Manager.DisplayMode.ObjectsCycle(); }
	if (window[Keys::D2] == State::Press) { SceneObject_Manager.DisplayMode.IndicatorsCycle(); }

	if (window[Keys::F5] == State::Press)
	{
		SceneReMake();
	}

	// do Hover and Select in this function as well ?
}



void Light3DContext::ViewFunc()
{
	{
		VectorF2 pos;
		if (!window.MouseManager.CursorModeIsLocked())
		{
			pos = window.Size.Convert(window.MouseManager.CursorPosition());
		}
		View.Ray = RayF3(View.Trans.Position, View.Trans.Rotation.forward(VectorF3(pos.X, pos.Y, 1)));
		// FOV is currently fixed at 90, but would also effact the ViewRay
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



//#include "NewPolyHedra/UserInterface/Object.hpp"
//static unsigned int DisplayTestIndex = 0;
/*__attribute__((unused)) static void DisplayTest(const DisplaySize & display_size, const View3D & view, PolyHedra & polyHedra, const Trans3D & trans)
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
}*/
////DisplayProjectTestCode. put this in Frame()
//{
//	//if (window[Keys::PageUp  ] == State::Press) { DisplayTestIndex++; std::cout << "DisplayTestIndex:" << DisplayTestIndex << '\n'; }
//	//if (window[Keys::PageDown] == State::Press) { DisplayTestIndex--; std::cout << "DisplayTestIndex:" << DisplayTestIndex << '\n'; }
//	//{
//	//	static Trans3D trans(VectorF3(0, 0, 0), EulerAngle3D::Degrees(60, 15, 30));
//	//	//trans.Rotation.Y2 += Angle::Degrees(15) * frame_time.Delta;
//	//	//trans.Rotation.X1 += Angle::Degrees(20) * frame_time.Delta;
//	//	//trans.Rotation.Z0 += Angle::Degrees(25) * frame_time.Delta;
//	//	TransScaleColor3D::Object obj(*Cube);
//	//	obj.Data().Trans = trans;
//	//	obj.Data().Scale = 8;
//	//	obj.ShowWire();
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(-8, -8, -8))));
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(+8, -8, -8))));
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(-8, +8, -8))));
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(+8, +8, -8))));
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(-8, -8, +8))));
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(+8, -8, +8))));
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(-8, +8, +8))));
//	//	DisplayTest(window.Size, View, *Cube, trans.forward(Trans3D(VectorF3(+8, +8, +8))));
//	//}
//}

void Light3DContext::Frame(FrameTime frame_time)
{
	User(frame_time);

	//PolyHedraPalletUpdate();
	SceneObject_Manager.Update();

	ViewFunc();

	if (window[Keys::Menu] == State::Press) { Control_Tree_ToText(UISceneObject, ""); }

	GraphicsMake();
	GraphicsDraw();
	NewPolyHedraManager.CleanObjects();
}

void Light3DContext::Resize(DisplaySize display_size)
{
	LayoutMultiform.DisplaySize.ChangeData(display_size);
	UIManager.Resize(display_size);
}



void Light3DContext::MouseMove(MoveArgs args)		{ UIManager.MouseMove(args); }
void Light3DContext::MouseClick(ClickArgs args)		{ UIManager.MouseClick(args); }
void Light3DContext::MouseScroll(ScrollArgs args)	{ UIManager.MouseScroll(args); }
void Light3DContext::MouseDrag(DragArgs args)		{ UIManager.MouseDrag(args); }

void Light3DContext::KeyBoardKey(KeyArgs args)		{ UIManager.KeyBoardKey(args); }
void Light3DContext::KeyBoardText(TextArgs args)	{ UIManager.KeyBoardText(args); }
