#include <iostream>

#include "FileInfo.hpp"

#include "FileParsing/TextCommand/Loop.hpp"
#include "FileParsing/TextCommand/Exceptions.hpp"
#include "FileParsing/TextCommand/FuncNormal.hpp"

struct TestParser : public TextCommand::Loop
{
	void CommandsPut()
	{
		Commands.Insert(new TextCommand::FuncNormal("idle",		this, &TestParser::Func_Idle));
		Commands.Insert(new TextCommand::FuncNormal("log",		this, &TestParser::Func_Log));
		Commands.Insert(new TextCommand::FuncNormal("throw",	this, &TestParser::Func_Throw));
		Commands.Insert(new TextCommand::FuncNormal("throwN",	this, &TestParser::Func_ThrowN));
	}

	void	Func_Idle(const TextCommand::Args & cmd_args)
	{
		(void)cmd_args;
	}
	void	Func_Log(const TextCommand::Args & cmd_args)
	{
		std::cout << "log: " << cmd_args << '\n';
	}
	void	Func_Throw(const TextCommand::Args & cmd_args)
	{
		throw TextCommand::Exception::CommandGeneric(cmd_args, "(text here)");
	}
	void	Func_ThrowN(const TextCommand::Args & cmd_args)
	{
		if (!(cmd_args.Count() >= 1)) { throw TextCommand::Exception::ArgumentInvalidCount(cmd_args, "n >= 1"); }
		if (cmd_args.ToString(0) == "test")
		{
			throw TextCommand::Exception::ArgumentGeneric(cmd_args, 0, "(text here)");
		}
		else
		{
			throw TextCommand::Exception::ArgumentInvalid(cmd_args, cmd_args.ToUInt(0), "(text here)");
		}
	}
};

int main()
{
	FileInfo file("_.test");
	{
		TestParser parser;
		parser.CommandsPut();
		parser.ParseFile(file);
	}
	return 0;
}
