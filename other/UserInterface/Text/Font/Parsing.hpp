#ifndef  UI_TEXT_FONT_PARSING_HPP
# define UI_TEXT_FONT_PARSING_HPP

# include "FileInfo.hpp"
# include "Text/Font/Font.hpp"

# include "ValueType/Vector/F2.hpp"

# include <string>
# include <exception>

# include "FileParsing/TextCommand/Loop.hpp"
namespace TextCommand { class Args; };

# include "FileParsing/TextCommand/Loop.hpp"

namespace UI
{

namespace Text
{

struct Font::ParsingData : public TextCommand::Loop
{
	Font *				Data = nullptr;

	VectorF2			Scale;
	CharacterRange *	Range = nullptr;

	ParsingData();
	~ParsingData();

	void	Parse_Type(const TextCommand::Args & cmd_args);

	void	Parse_Image(const TextCommand::Args & cmd_args);
	void	Parse_Scale(const TextCommand::Args & cmd_args);
	void	Parse_Character(const TextCommand::Args & cmd_args);

	void	Parse_Range(const TextCommand::Args & cmd_args);

	~ParsingData() = default;
	ParsingData();
};

};

};

#endif