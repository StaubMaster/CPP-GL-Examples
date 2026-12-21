#ifndef  PAUSE_MENU_HPP
# define PAUSE_MENU_HPP

# include "Control/General/Manager.hpp"
# include "Control/_Include.hpp"

struct ContextNoisePlane;

struct PauseMenu : public UI::Control::Form
{
	ContextNoisePlane &		Context;

	UI::Control::Button		Continue;
	UI::Control::Button		Options;
	UI::Control::Button		Debug;
	UI::Control::Button		Exit;

	~PauseMenu();
	PauseMenu(ContextNoisePlane & context);

	void	ContinueFunc(MouseButtonArgs args);
	void	OptionsFunc(MouseButtonArgs args);
	void	DebugFunc(MouseButtonArgs args);
	void	ExitFunc(MouseButtonArgs args);
};

#endif