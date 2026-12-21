#include "SceneObject/General/Parsing.hpp"

// FileParsing
#include "FileParsing/TextCommand/Args.hpp"
#include "FileParsing/TextCommand/Exceptions.hpp"
#include "FileParsing/TextCommand/FuncNormal.hpp"

// PolyHedra
#include "PolyHedra/.hpp"
#include "PolyHedra/Generate.hpp"
#include "PolyHedra/Manager.hpp"

// NewPolyHedra
#include "Special/Basic3D/Logical/Data.hpp"
#include "Special/Basic3D/Logical/ObjectManager.hpp"

// SceneObject
#include "SceneObject/.hpp"
#include "SceneObject/PolyHedraObject.hpp"
#include "SceneObject/LightAmbient.hpp"
#include "SceneObject/LightDirection.hpp"
#include "SceneObject/LightPoint.hpp"
#include "SceneObject/LightSpot.hpp"

// Debug
#include <iostream>

// Context
#include "Context.hpp"



//template<> const float & SceneParsingData::ToVariable<float>(const TextCommand::Args & cmd_args, unsigned int idx) const
template<> float SceneParsingData::ToVariable<float>(const TextCommand::Args & cmd_args, unsigned int idx) const
{
	return ParsingVariable::Float::Parse(Variables, cmd_args.ToString(idx));
}

static void CheckThrow(const TextCommand::Args & cmd_args, bool check, const char * str)
{
	if (!check)
	{
		throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, str);
	}
}

void SceneParsingData::Change_Variable(const TextCommand::Args & cmd_args)
{
	CheckThrow(cmd_args, cmd_args.Count() >= 2, "n >= 2");
	//std::cout << "var:: " << cmd_args.Split(0) << '\n';
	std::string type = cmd_args.ToString(0);
	std::string name = cmd_args.ToString(1);
	// split type check into CommandDecider ?
	// also handle array as a variant of the normal type

	if (type == "~")
	{
		CheckThrow(cmd_args, cmd_args.Count() == 2, "n == 2");
		// remove Variable
	}
	else if (type == "float")
	{
		CheckThrow(cmd_args, cmd_args.Count() == 3, "n == 3");
		/*if (cmd_args.ToString(2) == "return")
		{ }
		else*/
		{
			Variables.Set(name, ToVariable<float>(cmd_args, 2));
		}
	}
	else if (type == "Trans3D")
	{
		CheckThrow(cmd_args, cmd_args.Count() == 8, "n == 8");
		Trans3D trans(
			VectorF3(
				ToVariable<float>(cmd_args, 2),
				ToVariable<float>(cmd_args, 3),
				ToVariable<float>(cmd_args, 4)
			),
			EulerAngle3D::Degrees(
				ToVariable<float>(cmd_args, 5),
				ToVariable<float>(cmd_args, 6),
				ToVariable<float>(cmd_args, 7)
			)
		);
		Variables.Set(name, trans);
	}
	else if (type == "File")
	{
		CheckThrow(cmd_args, cmd_args.Count() == 3, "n == 3");
		FileInfo file = File.Directory().File(cmd_args.ToString(2).c_str());
		if (!file.Exists()) { throw TextCommand::Exception::ArgumentInvalid(cmd_args, 0, "Bad File"); }
		Variables.Set(name, file);
	}
}



SceneParsingData::SceneParsingData(SceneObject_Manager & manager, Editor3DContext & context)
	: TextCommand::Loop()
	, Manager(manager)
	, Context(context)
{
	Commands.Insert(new TextCommand::FuncNormal("var",				this, &SceneParsingData::Change_Variable));

	Commands.Insert(new TextCommand::FuncNormal("arrange_new",		this, &SceneParsingData::Parse_Arrange_New));
	Commands.Insert(new TextCommand::FuncNormal("arrange_put",		this, &SceneParsingData::Parse_Arrange_Put));
	Commands.Insert(new TextCommand::FuncNormal("arrange_done",		this, &SceneParsingData::Parse_Arrange_Done));

	Commands.Insert(new TextCommand::FuncNormal("LightAmbient",		this, &SceneParsingData::Parse_LightAmbient));
	Commands.Insert(new TextCommand::FuncNormal("LightDirectionD",	this, &SceneParsingData::Parse_LightDirectionD));
	Commands.Insert(new TextCommand::FuncNormal("LightPoint",		this, &SceneParsingData::Parse_LightPoint));
	Commands.Insert(new TextCommand::FuncNormal("LightSpotT",		this, &SceneParsingData::Parse_LightSpotT));
}

void SceneParsingData::Parse_Arrange_New(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 0)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 0"); }

	PolyHedraArrangement * arrangement = new PolyHedraArrangement();
	arrangement -> Parent = Arrangement;
	Arrangement -> Children.Insert(arrangement);

	Arrangement = arrangement;
}
void SceneParsingData::Parse_Arrange_Put(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 2)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 2"); }

	if (Arrangement == nullptr) { throw TextCommand::Exception::CommandInvalid(cmd_args, "missing Arrangement"); }

	PolyHedraPlacement placement;
	placement.File = ToVariable<FileInfo>(cmd_args, 0);
	placement.Trans = ToVariable<Trans3D>(cmd_args, 1);

	Arrangement -> Placements.Insert(placement);
}
void SceneParsingData::Parse_Arrange_Done(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 0)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 0"); }

	if (Arrangement == nullptr) { throw TextCommand::Exception::CommandInvalid(cmd_args, "missing Arrangement"); }
	if (Arrangement -> Parent == nullptr) { throw TextCommand::Exception::CommandInvalid(cmd_args, "Arrangement has no Parent"); }

	Arrangement = Arrangement -> Parent;
}

void SceneParsingData::Parse_LightAmbient(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 10)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 10"); }

	LightBase * light = Context.LightManager.TakeAmbient();
	if (light == nullptr)
	{
		throw TextCommand::Exception::CommandInvalid(cmd_args, "All Ambient Lights taken");
	}
	light -> Intensity = cmd_args.ToFloat(0);
	light -> Color.R = cmd_args.ToFloat(1);
	light -> Color.G = cmd_args.ToFloat(2);
	light -> Color.B = cmd_args.ToFloat(3);

	Trans3D trans;
	trans.Position.X = cmd_args.ToFloat(4);
	trans.Position.Y = cmd_args.ToFloat(5);
	trans.Position.Z = cmd_args.ToFloat(6);
	trans.Rotation.Z0 = Angle::Degrees(cmd_args.ToFloat(7));
	trans.Rotation.X1 = Angle::Degrees(cmd_args.ToFloat(8));
	trans.Rotation.Y2 = Angle::Degrees(cmd_args.ToFloat(9));

	SceneObject_LightAmbient * obj = new SceneObject_LightAmbient();
	obj -> Light = light;
	obj -> Data.Trans = trans;
	Manager.Collection.Objects.Insert(obj);
}
void SceneParsingData::Parse_LightDirectionD(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 10)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 10"); }

	LightDirection * light = Context.LightManager.TakeDirection();
	if (light == nullptr)
	{
		throw TextCommand::Exception::CommandInvalid(cmd_args, "All Directional Lights taken");
	}
	light -> Base.Intensity = cmd_args.ToFloat(0);
	light -> Base.Color.R = cmd_args.ToFloat(1);
	light -> Base.Color.G = cmd_args.ToFloat(2);
	light -> Base.Color.B = cmd_args.ToFloat(3);
	light -> Dir.X = cmd_args.ToFloat(4);
	light -> Dir.Y = cmd_args.ToFloat(5);
	light -> Dir.Z = cmd_args.ToFloat(6);

	Trans3D trans;
	trans.Position.X = cmd_args.ToFloat(7);
	trans.Position.Y = cmd_args.ToFloat(8);
	trans.Position.Z = cmd_args.ToFloat(9);

	SceneObject_LightDirection * obj = new SceneObject_LightDirection();
	obj -> Light = light;
	obj -> Data.Trans = trans;
	Manager.Collection.Objects.Insert(obj);
}
void SceneParsingData::Parse_LightPoint(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 10)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 10"); }

	LightPoint * light = Context.LightManager.TakePoint();
	if (light == nullptr)
	{
		throw TextCommand::Exception::CommandInvalid(cmd_args, "All Point Lights taken");
	}
	light -> Base.Intensity = cmd_args.ToFloat(0);
	light -> Base.Color.R = cmd_args.ToFloat(1);
	light -> Base.Color.G = cmd_args.ToFloat(2);
	light -> Base.Color.B = cmd_args.ToFloat(3);
	light -> Pos.X = cmd_args.ToFloat(4);
	light -> Pos.Y = cmd_args.ToFloat(5);
	light -> Pos.Z = cmd_args.ToFloat(6);

	Trans3D trans;
	trans.Rotation.Z0 = Angle::Degrees(cmd_args.ToFloat(7));
	trans.Rotation.X1 = Angle::Degrees(cmd_args.ToFloat(8));
	trans.Rotation.Y2 = Angle::Degrees(cmd_args.ToFloat(9));

	SceneObject_LightPoint * obj = new SceneObject_LightPoint();
	obj -> Light = light;
	obj -> Data.Trans = trans;
	Manager.Collection.Objects.Insert(obj);
}
void SceneParsingData::Parse_LightSpotT(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 12)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 12"); }

	LightSpot * light = Context.LightManager.TakeSpot();
	if (light == nullptr)
	{
		throw TextCommand::Exception::CommandInvalid(cmd_args, "All Spot Lights taken");
	}
	light -> Base.Intensity = cmd_args.ToFloat(0);
	light -> Base.Color.R = cmd_args.ToFloat(1);
	light -> Base.Color.G = cmd_args.ToFloat(2);
	light -> Base.Color.B = cmd_args.ToFloat(3);
	light -> Range = RangeF(cmd_args.ToFloat(10), cmd_args.ToFloat(11));

	light -> Pos.X = cmd_args.ToFloat(4);
	light -> Pos.Y = cmd_args.ToFloat(5);
	light -> Pos.Z = cmd_args.ToFloat(6);
	light -> Dir.X = cmd_args.ToFloat(7) - (light -> Pos.X);
	light -> Dir.Y = cmd_args.ToFloat(8) - (light -> Pos.Y);
	light -> Dir.Z = cmd_args.ToFloat(9) - (light -> Pos.Z);

	Trans3D trans;

	SceneObject_LightSpot * obj = new SceneObject_LightSpot();
	obj -> Light = light;
	obj -> Data.Trans = trans;
	Manager.Collection.Objects.Insert(obj);
}

/*void SceneParsingData::Other_Scene(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 1)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 1"); }
}*/
