#include "CompoundStruct.hpp"
#include "TextStruct.hpp"
#include <iostream>

int main()
{
	std::cout << "(++) main\n";
	{
		TextStruct text;
		text.Text = "test";
		CompoundStruct compound;
		compound.Template.func_val = TextStruct::Func_val;
		compound.Template.func_ref = TextStruct::Func_ref;
		std::cout << "\n";
		{
			std::cout << "{++} main\n";
			compound.Func_val(text);
			std::cout << "{--} main\n";
		}
		std::cout << "\n";
		{
			std::cout << "{++} main\n";
			compound.Func_ref(text);
			std::cout << "{--} main\n";
		}
		std::cout << "\n";
	}
	std::cout << "(--) main\n";
	return 0;
}
