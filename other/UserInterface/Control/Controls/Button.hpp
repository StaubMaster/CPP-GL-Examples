#ifndef  UI_CONTROL_BUTTON_HPP
# define UI_CONTROL_BUTTON_HPP

# include "Control/General/BaseText.hpp"

# include "Generics/Function/Pointer.hpp"

namespace UI
{
namespace Control_
{
class Button : public BaseText
{
	protected: public:
	ColorF4		ColorHover;
	protected:
	ColorF4		Color() const override;

	public:
	Function::Pointer<MouseButtonArgs>	ClickFunc; // FuncClick

	public:
	Button();

	public: // does this need to be public ?
	void	RelayClick(MouseButtonArgs args) override;
};
};
};

#endif