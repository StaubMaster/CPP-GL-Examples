#ifndef  TEMPLATE_STRUCT_HPP
# define TEMPLATE_STRUCT_HPP

# include <iostream>

template <
	typename ... Args
>
struct TemplateStruct
{
	void (*func_val)(Args ...) = nullptr;
	void (*func_ref)(const Args & ...) = nullptr;

	void Func_val(const Args & ... args)
	{
		std::cout << "(++) TestTemplateFunc\n";
		func_val(args ...);
		std::cout << "(--) TestTemplateFunc\n";
	}
	void Func_ref(const Args & ... args)
	{
		std::cout << "(++) TestTemplateFunc\n";
		func_ref(args ...);
		std::cout << "(--) TestTemplateFunc\n";
	}
};

#endif