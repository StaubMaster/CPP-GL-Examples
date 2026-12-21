#ifndef  UI_MANAGER_HPP
# define UI_MANAGER_HPP

struct MoveArgs;
struct MouseButtonArgs;
struct ScrollArgs;
struct MouseDragArgs;
struct KeyArgs;
struct TextArgs;
// struct HoverArgs;

# include "Control/Graphics/Manager.hpp"
# include "Text/Manager.hpp"
# include "Graph/Manager.hpp"

# include "Display/DisplaySize.hpp"
# include "Control/Window.hpp"

struct CursorManager;

namespace UI
{

class Manager
{
	public:
	CursorManager &		Cursor;

	public:
	ControlGraphics::Manager	ControlManager;
	Text::Manager				TextManager;
	Graph::Manager				GraphManager;



	UI::Control_::Window		Window;



	// put this in Window and Forms
	// Window should look for Forms
	// Forms should look for Controls
	//Control::ControlDisplay *		Hovering;
	//Control::ControlDisplay *		Selected;

	//Form *	BoxChanging;



	public:
	~Manager() = default;
	Manager() = delete;
	Manager(const Manager & other) = delete;
	Manager & operator=(const Manager & other) = delete;
	Manager(CursorManager & cursor);

	public:
	//void	MouseMove(MoveArgs args);
	void	MouseClick(MouseButtonArgs args);
	void	MouseDrag(MouseDragArgs args);
	void	MouseScroll(ScrollArgs args);
	void	KeyBoardKey(KeyArgs args);
	void	KeyBoardText(TextArgs args);

	public:
	void	UpdateMouse(DisplayPosition mouse_pos);
	void	Resize(DisplaySize display_size);
	void	Update();

	public:
	void	ChangeMedia(const DirectoryInfo & dir);

	//private:
	//bool	GraphicsExist;

	public:
	void	GraphicsCreate();
	void	GraphicsDelete();
	void	GraphicsInit();

	void	GraphicsClear();
	void	GraphicsMake();
	void	GraphicsDone();

	void	GraphicsDraw();
};

};

#endif