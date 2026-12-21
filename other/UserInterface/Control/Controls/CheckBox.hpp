#ifndef  UI_CONTROL_CHECKBOX_HPP
# define UI_CONTROL_CHECKBOX_HPP

# include "Control/Control.hpp"

# include "Generics/Function/Pointer.hpp"

namespace UI
{
namespace Control_
{
class CheckBox : public Control
{
	public:
	Function::Pointer<MouseButtonArgs>	ClickFunc;

	private:
	bool	Checked;

	private:
	ColorF4		ColorHover;
	ColorF4		ColorChecked;
	ColorF4		ColorCheckedHover;

	public:
	CheckBox();

	public:
	bool	IsChecked();
	void	Toggle();
	void	Check(bool state);

	protected:
	//void	ColorUpdate() override;
	ColorF4		Color() const override;

	protected:
	void	RelayClick(MouseButtonArgs params) override;
};
};
};

#endif