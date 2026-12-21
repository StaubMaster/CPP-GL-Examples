#ifndef  COMPOUND_STRUCT_HPP
# define COMPOUND_STRUCT_HPP

# include <string>
# include "TemplateStruct.hpp"

struct TextStruct;

struct CompoundStruct
{
	TemplateStruct<TextStruct>	Template;
	void	Func_val(TextStruct text);
	void	Func_ref(const TextStruct & text);
};

#endif