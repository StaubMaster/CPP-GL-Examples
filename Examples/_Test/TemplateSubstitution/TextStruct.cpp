#include "TextStruct.hpp"
#include <iostream>

TextStruct::~TextStruct()
{
	std::cout << "---- TextStruct()\n";
}
TextStruct::TextStruct()
{
	std::cout << "++++ TextStruct()\n";
}
TextStruct::TextStruct(const TextStruct & other)
	: Text(other.Text)
{
	std::cout << "+==+ TextStruct()\n";
}
TextStruct & TextStruct::operator=(const TextStruct & other)
{
	std::cout << "-==- TextStruct\n";
	Text = other.Text;
	return *this;
}



void TextStruct::Func_val(TextStruct arg)
{
	std::cout << "(++) TextStruct::Func_val\n";
	std::cout << "TextStruct::Func " << '"' << arg.Text << '"' << '\n';
	std::cout << "(--) TextStruct::Func_val\n";
}
void TextStruct::Func_ref(const TextStruct & arg)
{
	std::cout << "(++) TextStruct::Func_ref\n";
	std::cout << "TextStruct::Func " << '"' << arg.Text << '"' << '\n';
	std::cout << "(--) TextStruct::Func_ref\n";
}
