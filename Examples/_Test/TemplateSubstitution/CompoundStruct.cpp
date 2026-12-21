#include "CompoundStruct.hpp"
#include "TextStruct.hpp"
#include <iostream>

void CompoundStruct::Func_val(TextStruct text)
{
	std::cout << "(++) CompoundStruct::Func_val\n";
	Template.Func_val(text);
	std::cout << "(--) CompoundStruct::Func_val\n";
}
void CompoundStruct::Func_ref(const TextStruct & text)
{
	std::cout << "(++) CompoundStruct::Func_val\n";
	Template.Func_ref(text);
	std::cout << "(--) CompoundStruct::Func_val\n";
}
