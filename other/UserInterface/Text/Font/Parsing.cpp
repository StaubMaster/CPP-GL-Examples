#include "Text/Font/Parsing.hpp"

#include "FileParsing/TextCommand/Args.hpp"
#include "FileParsing/TextCommand/ArgsStream.hpp"
#include "FileParsing/TextCommand/Exceptions.hpp"

#include "FileInfo.hpp"
#include "DirectoryInfo.hpp"

#include "Debug.hpp"



UI::Text::Font::ParsingData::ParsingData()
	: Scale(VectorF2(1, 1))
{ }



/*void UI::Text::Font::ParsingData::Parse(const TextCommand::Args & cmd_args)
{
	std::string name = cmd_args.Name();

	if (name == "")				{ }
	else if (name == "Type")	{ Parse_Type(cmd_args); }

	else if (name == "Image")		{ Parse_Image(cmd_args); }
	else if (name == "Scale")		{ Parse_Scale(cmd_args); }
	else if (name == "Character")	{ Parse_Character(cmd_args); }
	else if (name == "Range")		{ Parse_Range(cmd_args); }

	else							{ throw TextCommand::Exception::Unknown(cmd_args); }
}*/

void UI::Text::Font::ParsingData::Parse_Type(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 1)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 1"); }
}

void UI::Text::Font::ParsingData::Parse_Image(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 1)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 1"); }

	DirectoryInfo dir(File.Directory());
	FileInfo imgFile(dir.File(cmd_args.ToString(0).c_str()));
	if (imgFile.Exists())
	{
		Image img = imgFile.LoadImage();
		if (!img.Empty())
		{
			Data -> AtlasTexture = img;
		}
	}
}
void UI::Text::Font::ParsingData::Parse_Scale(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 2)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 2"); }

	Scale = VectorF2(cmd_args.ToFloat(0), cmd_args.ToFloat(1));
}
void UI::Text::Font::ParsingData::Parse_Character(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 5)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 5"); }

	VectorF2 pos(cmd_args.ToFloat(1), cmd_args.ToFloat(2));
	VectorF2 size(cmd_args.ToFloat(3), cmd_args.ToFloat(4));

	if (cmd_args.ToString(0) == "Default")
	{
		Data -> DefaultCharacter.Box.Min = pos / Scale;
		Data -> DefaultCharacter.Box.Max = (pos + size) / Scale;
	}
	else
	{
		Character chr;
		chr.Code = cmd_args.ToUInt(0);
		chr.Box.Min = (pos / Scale);
		chr.Box.Max = (pos + size) / Scale;
		if (Range == nullptr)
		{
			Data -> Characters.Insert(chr);
		}
		else
		{
			Range -> Characters.Insert(chr);
		}
	}
}

void UI::Text::Font::ParsingData::Parse_Range(const TextCommand::Args & cmd_args)
{
	if (!(cmd_args.Count() == 0 || cmd_args.Count() == 2)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n == 0 || n == 2"); }

	if (cmd_args.Count() == 0)
	{
		if (Range != nullptr)
		{
			Range -> Characters.Trim();
			Range = nullptr;
		}
	}
	else
	{
		if (Range != nullptr)
		{
			Range -> Characters.Trim();
		}
		Range = new CharacterRange();
		Range -> CodeMin = cmd_args.ToUInt(0);
		Range -> CodeMax = cmd_args.ToUInt(1);
		Data -> CharacterRanges.Insert(Range);
	}
}



#include "FileParsing/TextCommand/FuncNormal.hpp"

UI::Text::Font * UI::Text::Font::Parse(const FileInfo & file)
{
	ParsingData parser;
	parser.Data = new UI::Text::Font();
	parser.Commands.Insert(new TextCommand::FuncNormal("Type",		&parser, &ParsingData::Parse_Type));
	parser.Commands.Insert(new TextCommand::FuncNormal("Image",		&parser, &ParsingData::Parse_Image));
	parser.Commands.Insert(new TextCommand::FuncNormal("Scale",		&parser, &ParsingData::Parse_Scale));
	parser.Commands.Insert(new TextCommand::FuncNormal("Character",	&parser, &ParsingData::Parse_Character));
	parser.Commands.Insert(new TextCommand::FuncNormal("Range",		&parser, &ParsingData::Parse_Range));
	parser.ParseFile(file);
	/*TextCommand::ArgsStream stream(file.LoadText());
	TextCommand::Args cmd_args;
	while (stream.Continue(cmd_args))
	{
		data.Parse(cmd_args);
	}*/

	parser.Data -> Characters.Trim();
	parser.Data -> CharacterRanges.Trim();

	return parser.Data;
}
