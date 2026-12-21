#ifndef  CONTEXT_BASE_HPP
# define CONTEXT_BASE_HPP

# include "DirectoryInfo.hpp"

# include "Window.hpp"

# include "Generics/Function/Object.hpp"
# include "Generics/Function/Static.hpp"

struct ContextBase // I dont like this being in Miscellaneous
{
	static ::Window *							WindowPointer;
	static ::Function::Static<ContextBase *>	NewContext;

	static void		Quit();
	static void		Change(Function::Static<ContextBase*>::FunctionType new_context);



	::Window &		window;
	DirectoryInfo	MediaDirectory;

	virtual ~ContextBase();
	ContextBase();

	virtual void	Init() = 0;
	virtual void	Free() = 0;

	virtual void	Frame(FrameData frame_data) = 0;

	virtual void	ResizeFunc(DisplaySize display_size) = 0;

	virtual void	KeyFunc(KeyArgs args) = 0;
	virtual void	TextFunc(TextArgs args) = 0;
	virtual void	MouseButtonFunc(MouseButtonArgs args) = 0;
	virtual void	MouseMoveFunc(MouseMoveArgs args) = 0;
	virtual void	MouseDragFunc(MouseDragArgs args) = 0;
	virtual void	ScrollFunc(ScrollArgs args) = 0;

	void	Run();
};

#endif