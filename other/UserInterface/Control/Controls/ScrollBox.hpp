#ifndef  UI_CONTROL_SCROLL_BOX_HPP
# define UI_CONTROL_SCROLL_BOX_HPP

# include "Control/Control.hpp"
# include "Control/Controls/Slider.hpp"

namespace UI
{
namespace Control_
{
class ScrollBox;
class ScrollContent : public Control
{
	public:
	ScrollBox &		Box;

	public:
	float	CalcRatio(float & control_range_size, float & content_size);

	public:
	ScrollContent(ScrollBox & box);

	public:
	void	AnchorUpdate() override;

	public:
	void	StackUpdate() override;
};
class ScrollBox : public Control
{
	private: public:
	ScrollContent	Content;
	Slider			ScrollBar;

	public:
	ScrollBox();

	public:
	void	ChildClear() override;
	void	ChildInsert(Control & control) override;
	void	ChildRemove(Control & control) override;
	using	Control::ChildRemove;
	using	Control::ChildInsert;

	public:
	void	ScrollNone();
	void	ScrollCalc();
	void	ScrollFunc(float val);

	public:
	/*
		this only works if this control is being hovered
		it should if this or any child is being hovered
		and non of the children absorb the scroll themselves

		when scrolling (any user relay ?)
		return a bool. true if absorben, false if not
		give scroll args to hovering
		if not absorbed, give to parent
		loop until absorbed or no parent
	*/
	void	RelayScroll(ScrollArgs args) override;
};
};
};

#endif