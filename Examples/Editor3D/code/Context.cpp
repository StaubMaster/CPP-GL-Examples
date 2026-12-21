#include "Context.hpp"
#include "UnitToString.hpp"

// User
#include "User/KeyBoard/Keys.hpp"
#include "User/Mouse/MouseButtons.hpp"
#include "User/Haptic/State.hpp"

// ValueType
#include "ValueType/Ray/Hit/F3Type.hpp"
#include "ValueType/_Include.hpp"
#include "ValueType/_Show.hpp"

// PolyHedra
#include "PolyHedra/Generate.hpp"

// Graphics
#include "Graphics/Shader/Code.hpp"

// SceneObject
#include "SceneObject/.hpp"
#include "SceneObject/PolyHedraObject.hpp"
#include "SceneObject/LightAmbient.hpp"
#include "SceneObject/LightDirection.hpp"
#include "SceneObject/LightPoint.hpp"
#include "SceneObject/LightSpot.hpp"

// Debug
#include <iostream>
#include "Debug.hpp"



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



bool Editor3DContext::IsHoveringControl() const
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



void Editor3DContext::UserChange_ChangeObject(const SceneObject * obj)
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
/*void Editor3DContext::PolyHedraPalletChangeFunc(MouseButtonArgs args)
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
/*void Editor3DContext::PolyHedraPalletUpdate()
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



void Editor3DContext::ToSceneObjects(PolyHedraStuff & polyhedra_stuff, const PolyHedraPlacement & placement)
{
	SceneObject_Manager.Collection.Objects.Insert(new SceneObject_PolyHedraObject(
		&polyhedra_stuff.DisplayObject_Basic_Take(placement.File),
		placement.Trans
	));
}
void Editor3DContext::ToSceneObjects(PolyHedraStuff & polyhedra_stuff, const PolyHedraArrangement & arrangement)
{
	for (unsigned int i = 0; i < arrangement.Placements.Count(); i++)
	{
		ToSceneObjects(polyhedra_stuff, arrangement.Placements[i]);
	}
	for (unsigned int i = 0; i < arrangement.Children.Count(); i++)
	{
		ToSceneObjects(polyhedra_stuff, *arrangement.Children[i]);
	}
}

#include "SceneObject/General/Parsing.hpp"
#include "FileParsing/TextCommand/ArgsStream.hpp"
void Editor3DContext::SceneLoad(FileInfo file)
{
	PolyHedraArrangement arrangement;

	SceneParsingData parser(SceneObject_Manager, *this);
	parser.Arrangement = &arrangement;
	parser.ParseFile(file);

	//std::cout << "PolyHedraArrangement\n";
	//ToStringStream(arrangement, "");
	ToSceneObjects(PolyHedra, arrangement);
}
void Editor3DContext::SceneSave(FileInfo file)
{
	std::stringstream ss;
	file.SaveText(ss.str());
}

#include "PolyHedra/Entry.hpp"
void Editor3DContext::SceneReMake()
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
		LightManager.Clear();
		UserChange.MakeNone();
	}
	{
		DirectoryInfo media_dir(MediaDirectory.Directory("YMT/Light"));
		SceneObject_LightDirection::DisplayObject = &PolyHedra.DisplayObject_TSC_Take  (*PolyHedraGenerate::RegularHexaHedron());
		SceneObject_LightSpot::DisplayObject      = &PolyHedra.DisplayObject_Basic_Take(media_dir.File("Stage_Light.polyhedra"));
		SceneObject_LightAmbient::DisplayObject   = &PolyHedra.DisplayObject_TSC_Take  (media_dir.File("LightBulb.polyhedra"));
		SceneObject_LightPoint::DisplayObject     = &PolyHedra.DisplayObject_TSC_Take  (media_dir.File("LightBulb.polyhedra"));
	}
	{
		DirectoryInfo media_dir(MediaDirectory.Directory("YMT/Meta"));
		Change3D::VectorF3::MoveAxisX_DisplayObject     = &PolyHedra.DisplayObject_TSC_Take(media_dir.File("MoveAxis/AxisX.polyhedra"));
		Change3D::VectorF3::MoveAxisY_DisplayObject     = &PolyHedra.DisplayObject_TSC_Take(media_dir.File("MoveAxis/AxisY.polyhedra"));
		Change3D::VectorF3::MoveAxisZ_DisplayObject     = &PolyHedra.DisplayObject_TSC_Take(media_dir.File("MoveAxis/AxisZ.polyhedra"));
		Change3D::EulerAngle3D::SpinRingX_DisplayObject = &PolyHedra.DisplayObject_TSC_Take(media_dir.File("SpinRing/RingX.polyhedra"));
		Change3D::EulerAngle3D::SpinRingY_DisplayObject = &PolyHedra.DisplayObject_TSC_Take(media_dir.File("SpinRing/RingY.polyhedra"));
		Change3D::EulerAngle3D::SpinRingZ_DisplayObject = &PolyHedra.DisplayObject_TSC_Take(media_dir.File("SpinRing/RingZ.polyhedra"));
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



Editor3DContext::Editor3DContext(::Window & window, ::CursorManager & cursor, const Container::Array<FileInfo> & files)
	: Window(window)
	, MediaDirectory("../../media/")
	, ArgumentFiles(files)
	, MultiformLayout()
	//, MultiformDisplaySize("DisplaySize")
	, NewUniform_DisplaySize("DisplaySize")
	, UIManager(cursor)
{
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
	NewUniform_Layout.Register(View.NewUniform_Matrix);
	NewUniform_Layout.Register(View.NewUniform_Depth);
	NewUniform_Layout.Register(View.NewUniform_FOV);
	NewUniform_Layout.Register(LightManager.Uniform);
}



void Editor3DContext::GraphicsMedia()
{
	std::cout << "Editor3DContext::ChangeMedia ....\n";

	// MultiformLayout.Clear()

	PolyHedra.GraphicsMedia(MediaDirectory, MultiformLayout);

	UIManager.ChangeMedia(MediaDirectory);
	Container::Array<Uniform::Layout*> layouts({
		&UIManager.ControlManager.ShaderLayout,
		&UIManager.TextManager.ShaderLayout,
		&UIManager.GraphManager.ShaderLayout,
	});
	MultiformLayout.Register(layouts);

	std::cout << "Editor3DContext::ChangeMedia done\n";
}

void Editor3DContext::GraphicsCreate()
{
	std::cout << "Editor3DContext::GraphicsCreate ....\n";

	UIManager.GraphicsCreate();

	LightManager.GraphicsCreate();

	PolyHedra.GraphicsManager.GraphicsCreate();

	std::cout << "Editor3DContext::GraphicsCreate done\n";
}
void Editor3DContext::GraphicsDelete()
{
	std::cout << "Editor3DContext::GraphicsDelete ....\n";

	UIManager.GraphicsDelete();

	LightManager.GraphicsDelete();

	PolyHedra.GraphicsManager.GraphicsDelete();

	std::cout << "Editor3DContext::GraphicsDelete done\n";
}

void Editor3DContext::GraphicsInit()
{
	std::cout << "Editor3DContext::GraphicsInit ....\n";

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

	std::cout << "Editor3DContext::GraphicsInit done\n";
}

#include "Light/BufferData.hpp"

// GraphicsMake()
// does it fill Containers to be put into Buffers
// or
// does it put Data into Buffers so you only need to Draw
// ?
// the second is bad, since it would require binding the buffer twice
void Editor3DContext::GraphicsMake()
{
	// Uniforms

	View.NewUniform_Matrix.Assign(View.Matrix);

	// Instances

	PolyHedra.GraphicsManager.InstancesClear();
	PolyHedra.GraphicsManager.InstancesMake();

	SceneObject_Manager.Display();

	UserChange.IndicatorsUpdate(View, Window.Size);
	UserChange.IndicatorsDisplay();

	//ToStringStream(ObjectManagerBasic);
	//ToStringStream(ObjectManagerTSC);
	//std::cout << '\n';

	UIManager.GraphicsClear();
	UIManager.GraphicsMake();
	UIManager.GraphicsDone();
}
void Editor3DContext::GraphicsDraw()
{
	VertexArray::Base::BindNone();
	LightManager.GraphicsBind();

	// Draw

	GL::ClearColor(ClearColor.R, ClearColor.G, ClearColor.B, ClearColor.A);
	GL::Clear(GL::ClearMask::ColorBufferBit | GL::ClearMask::DepthBufferBit);

	PolyHedra.GraphicsBasic_Draw();

	PolyHedra.GraphicsTSC_Draw();

	GL::Clear(GL::ClearMask::DepthBufferBit);
	GL::Disable(GL::Capability::DepthTest);
	GL::Disable(GL::Capability::CullFace);
	UIManager.GraphicsDraw();

	PolyHedra.GraphicsUI_Draw();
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

void Editor3DContext::Make()
{
	MultiformLayout.LogInfo();

	std::cout << "Editor3DContext::Make() ....\n";

	ClearColor = ColorF4(0.1f, 0.1f, 0.1f);

	View.Init(ClearColor);

	GridMake();

	SceneReMake();

	UISceneObject.Hide();
	//UIPolyHedraPalletList.Hide();

	//UISceneObject.PolyHedraObject.PalletChange.ClickFunc.Assign(this, &Editor3DContext::PolyHedraPalletChangeFunc);

	Shader::Base::BindNone();
	LightManager.GraphicsInit();

	std::cout << "Editor3DContext::Make() done\n";
}

void Editor3DContext::Init()
{
	GraphicsMedia();

	std::cout << "Editor3DContext::Init() ....\n";

	GraphicsCreate();

	GraphicsInit();

	std::cout << "Editor3DContext::Init() done\n";

	Make();
}
void Editor3DContext::Free()
{
	std::cout << "Editor3DContext::Free() ....\n";

	GraphicsDelete();

	std::cout << "Editor3DContext::Free() done\n";
}



void Editor3DContext::User(FrameData frame_data)
{
	View.Update(frame_data);

	UIManager.UpdateMouse(frame_data.Cursor.DisplayPosition());
	UIManager.Update();

	if (frame_data.Keys[Keys::Enter] == HapticState::Press)
	{
		if (UISceneObject.IsVisible())
		{ UISceneObject.Hide(); }
		else
		{ UISceneObject.Show(); }
	}

	if (frame_data.Keys[Keys::Delete] == HapticState::Press)
	{
		SceneObject_Manager.SelectedRemove();
		UserChange_ChangeObject(SceneObject_Manager.Selected);
	}

	/*if (frame_data.Keys[Keys::Insert] == HapticState::Press)
	{
		NewPolyHedra::Basic3D::DisplayObject * manager = &PolyHedra.GraphicsBasic.TakeDisplayObject(PolyHedra.GraphicsPallets.Take(*Cube));
		Collection.Objects.Insert(new SceneObject_PolyHedraObject(manager, Trans3D()));
	}*/

	if (frame_data.Keys[Keys::D1] == HapticState::Press) { SceneObject_Manager.DisplayMode.ObjectsCycle(); }
	if (frame_data.Keys[Keys::D2] == HapticState::Press) { SceneObject_Manager.DisplayMode.IndicatorsCycle(); }

	if (frame_data.Keys[Keys::F5] == HapticState::Press)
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
			if (frame_data.MouseButtons[MouseButtons::MouseL] == HapticState::Press) { UserChange.MakeL(); }
			if (frame_data.MouseButtons[MouseButtons::MouseR] == HapticState::Press) { UserChange.MakeR(); }
		}
	}
	if (UserChange.IsSelected())
	{
		if (frame_data.Keys[Keys::Escape] == HapticState::Press)
		{
			UserChange.MakeNone();
			if (SceneObject_Manager.Selected != nullptr) // UserChange should never be active without a selected Object
			{
				SceneObject_Manager.Selected -> SetTrans(UserChange.Get());
				UISceneObject.Syncronize();
			}
		}
		// check for IsL and IsR ?
		if (frame_data.MouseButtons[MouseButtons::MouseL] == HapticState::Release) { UserChange.MakeDone(); }
		if (frame_data.MouseButtons[MouseButtons::MouseR] == HapticState::Release) { UserChange.MakeDone(); }
	}

	if (!IsHoveringControl() && UserChange.IsNone())
	{
		if (frame_data.MouseButtons[MouseButtons::MouseL] == HapticState::Press)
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
__attribute__((unused)) static void DisplayTest(FrameData frame_data, Editor3DContext & context)
{
	if (frame_data.Keys[Keys::PageUp  ] == HapticState::Press) { DisplayTestIndex++; std::cout << "DisplayTestIndex:" << DisplayTestIndex << '\n'; }
	if (frame_data.Keys[Keys::PageDown] == HapticState::Press) { DisplayTestIndex--; std::cout << "DisplayTestIndex:" << DisplayTestIndex << '\n'; }
	{
		static Trans3D trans(VectorF3(0, 0, 0), EulerAngle3D::Degrees(60, 15, 30));
		//trans.Rotation.Y2 += Angle::Degrees(15) * frame_time.Delta;
		//trans.Rotation.X1 += Angle::Degrees(20) * frame_time.Delta;
		//trans.Rotation.Z0 += Angle::Degrees(25) * frame_time.Delta;
		TransScaleColor3D::Object obj(*Cube);
		obj.Data().Trans = trans;
		obj.Data().Scale = 8;
		obj.ShowWire();
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(-8, -8, -8))));
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(+8, -8, -8))));
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(-8, +8, -8))));
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(+8, +8, -8))));
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(-8, -8, +8))));
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(+8, -8, +8))));
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(-8, +8, +8))));
		DisplayTest(frame_data.Size, context.View, *Cube, trans.forward(Trans3D(VectorF3(+8, +8, +8))));
	}
}



void Editor3DContext::Frame(FrameData frame_data)
{
	User(frame_data);
 
	//PolyHedraPalletUpdate();
	SceneObject_Manager.Update();

	//DisplayTest(*this);
	GridDraw();

	if (frame_data.Keys[Keys::Menu] == HapticState::Press) { Control_Tree_ToText(UISceneObject, ""); }

	GraphicsMake();
	GraphicsDraw();
	PolyHedra.GraphicsManager.CleanObjects();
}



void Editor3DContext::ResizeFunc(DisplaySize display_size)
{
	//MultiformDisplaySize.Assign(display_size);
	NewUniform_DisplaySize.Assign(display_size);
	UIManager.Resize(display_size);
}

void Editor3DContext::KeyFunc(KeyArgs args)		{ UIManager.KeyBoardKey(args); }
void Editor3DContext::TextFunc(TextArgs args)	{ UIManager.KeyBoardText(args); }

void Editor3DContext::MouseButtonFunc(MouseButtonArgs args)	{ UIManager.MouseClick(args); }
void Editor3DContext::MouseMoveFunc(MouseMoveArgs args)		{ /*UIManager.MouseMove(args);*/ (void)args; }
void Editor3DContext::MouseDragFunc(MouseDragArgs args)		{ UIManager.MouseDrag(args); }
void Editor3DContext::ScrollFunc(ScrollArgs args)			{ UIManager.MouseScroll(args); }
