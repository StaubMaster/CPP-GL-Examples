#ifndef  TEXT_STRUCT_HPP
# define TEXT_STRUCT_HPP

# include <string>

struct TextStruct
{
	std::string Text;
	~TextStruct();
	TextStruct();
	TextStruct(const TextStruct & other);
	TextStruct & operator=(const TextStruct & other);
	static void Func_val(TextStruct arg);
	static void Func_ref(const TextStruct & arg);
};

#endif