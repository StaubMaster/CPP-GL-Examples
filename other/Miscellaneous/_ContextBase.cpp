#include "ContextBase.hpp"

#include "Debug.hpp"
#include <iostream>
#include <sstream>



::Window *							ContextBase::WindowPointer = nullptr;
::Function::Static<ContextBase *>	ContextBase::NewContext;

void ContextBase::Quit()
{
	NewContext.Assign(nullptr);
	if (WindowPointer != nullptr)
	{
		WindowPointer -> ExitLoop();
	}
}
void ContextBase::Change(Function::Static<ContextBase*>::FunctionType new_context)
{
	NewContext.Assign(new_context);
	if (WindowPointer != nullptr)
	{
		WindowPointer -> ExitLoop();
	}
}



ContextBase::~ContextBase() { }
ContextBase::ContextBase()
	: window(*WindowPointer)
	, MediaDirectory("../media/")
{ }

void ContextBase::Run()
{
	window.CallBack_Init.Assign<ContextBase>(this, &ContextBase::Init);
	window.CallBack_Free.Assign<ContextBase>(this, &ContextBase::Free);
	window.CallBack_Frame.Assign<ContextBase>(this, &ContextBase::Frame);
	window.CallBack_Resize.Assign<ContextBase>(this, &ContextBase::ResizeFunc);

	window.Keys.CallBack_KeyEvent.Assign<ContextBase>(this, &ContextBase::KeyFunc);
	window.Keys.CallBack_TextEvent.Assign<ContextBase>(this, &ContextBase::TextFunc);

	window.MouseButtons.Callback_MouseButtonEvent.Assign<ContextBase>(this, &ContextBase::MouseButtonFunc);
	window.MouseButtons.Callback_MouseMoveEvent.Assign<ContextBase>(this, &ContextBase::MouseMoveFunc);
	window.MouseButtons.Callback_MouseDragEvent.Assign<ContextBase>(this, &ContextBase::MouseDragFunc);
	window.MouseButtons.Callback_ScrollEvent.Assign<ContextBase>(this, &ContextBase::ScrollFunc);

	Debug::Log << "<<<< Run Window" << Debug::Done;
	window.RunLoop();
	Debug::Log << ">>>> Run Window" << Debug::Done;
}
