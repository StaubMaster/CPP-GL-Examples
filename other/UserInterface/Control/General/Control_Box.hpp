#ifndef  UI_CONTROL_CONTROL_BOX_HPP
# define UI_CONTROL_CONTROL_BOX_HPP

# include "ValueType/_Include.hpp"

namespace UI
{
class Control_Box
{
	protected: public:
	BoxF2	BoxMargin;
	BoxF2	BoxBoarder;
	BoxF2	BoxPadding;
	/* rename
		I renamed these a bunch of times now
		Size... dosnt work because these are not Vectors, these are Boxes
		Box... dosnt work because these are not Boxes, these are Disntances
		Dist... might work ?
	*/

	protected: public:
	VectorF2	AnchorSize;
	BoxF2		AnchorDist;
	VectorF2	AnchorNormal;
	protected: public:
	enum class EAnchorType : unsigned char
	{
		None	= 0b00,
		Min		= 0b01,
		Max		= 0b10,
		Both	= 0b11,
	};
	EAnchorType		AnchorXType = EAnchorType::None;
	EAnchorType		AnchorYType = EAnchorType::None;

	protected: public:
	enum class EStackType // AutoStacker
	{
		None, // dont Stack Children
		Min, // Stack Children from Min while keeping Child Size
	};
	EStackType		StackXType = EStackType::None;
	EStackType		StackYType = EStackType::None;
	private:
	virtual	void	StackUpdate_Y_Min() = 0;

	protected: public:
	VectorF2		StackSize;
	private:
	virtual	void	StackSizeUpdate() = 0;

	protected: public:
	enum class ESizeLimitType
	{
		None, // ignore StackSize for Size
		//Min, // use StackSize as Min of Size
		//Max, // use StackSize as Max of Size
		Both, // use StackSize as Size
	};
	ESizeLimitType	SizeLimitXType = ESizeLimitType::None;
	ESizeLimitType	SizeLimitYType = ESizeLimitType::None;



	protected:			bool	AnchorUpdateIsRequested = false;
	public:				void	AnchorUpdateRequest();
	protected:	virtual	void	AnchorUpdate();
	//public:		virtual	void	AnchorUpdateRecursive() = 0;

	protected:			bool	StackUpdateIsRequested = false;
	public:				void	StackUpdateRequest();
	public:		virtual	void	StackUpdate();

	protected:			bool	SizeLimitUpdateIsRequested = false;
	public:				void	SizeLimitUpdateRequest();
	public:		virtual	void	SizeLimitUpdate();



	protected:
	virtual bool	MetaIs() const = 0;
	virtual BoxF2	MetaBoxCulling() const = 0;
	virtual BoxF2	MetaBoxContent() const = 0;

	public:
	BoxF2	BoxDisplay() const;
	BoxF2	BoxCulling() const;
	BoxF2	BoxContent() const;
	BoxF2	BoxExpanse() const;

	/* Update Order
		if Anchor is Both
			Dist.Min (const)
			Dist.Max (const)
			Size = (Dist.Min and Dist.Max and Parent.Size)
		if Anchor is Min (Max is inverse)
			Dist.Min (const)
			if SizeLimit
				Size = (Children.Size and Children.Margin)
			else
				Size (const)
			Dist.Max = (Dist.Min and Size)

		Anchor==Both needs Parent.Size
		Anchor==Min needs Children.Size
		which comes first ?
		you cannot have Both
		StackLimit and a Child with Anchor==Both are mutually exclusive
			how to prevent ?
		Update()
		{
			Stack()
			if (Anchor==Both)
				Dist.Min is kown
				Dist.Max is kown
				Size = (Dist.Min , Dist.Max)
				foreach Children.Update()
			else if (Anchor==Min)
				Dist.Min is known
				Size = ?
					Size is determined by Stack
					Stack is determined by Children.Size
					Childen.Size is known ?
					if Child has its own Stack
					so Children need to be updated first
				foreach Children.Update()
					update Stack and Size
				(Size = with SizeLimit)
				foreach Children.update()
					update Anchor
					if Child had its own Stack
					then that also needs to be done recursivly
					make AnchorUpdate a seperate loop
					that checks for AnchorType
					to prevent updating multiple times
						the flags already do that ?
		}
	*/

	public:
	virtual ~Control_Box() = default;
	Control_Box();
	Control_Box(const Control_Box & other) = delete;
	Control_Box & operator=(const Control_Box & other) = delete;



	private: public:
	float	PaddingBox_Get_X_Size() const;
	float	PaddingBox_Get_Y_Size() const;

	private: public:
	void	PaddingBox_Set_X_Size(float val);
	void	PaddingBox_Set_Y_Size(float val);

	private: public:
	float	MarginBox_Get_X_Min_Min() const;
	float	MarginBox_Get_X_Min_Max() const;
	float	MarginBox_Get_X_Max_Min() const;
	float	MarginBox_Get_X_Max_Max() const;
	float	MarginBox_Get_Y_Min_Min() const;
	float	MarginBox_Get_Y_Min_Max() const;
	float	MarginBox_Get_Y_Max_Min() const;
	float	MarginBox_Get_Y_Max_Max() const;

	private: public:
	void	MarginBox_Set_X_Min_Min(float val);
	void	MarginBox_Set_X_Min_Max(float val);
	void	MarginBox_Set_X_Max_Min(float val);
	void	MarginBox_Set_X_Max_Max(float val);
	void	MarginBox_Set_Y_Min_Min(float val);
	void	MarginBox_Set_Y_Min_Max(float val);
	void	MarginBox_Set_Y_Max_Min(float val);
	void	MarginBox_Set_Y_Max_Max(float val);



	public:
	void	Make_Anchor_X_Min(const Control_Box * other);
	void	Make_Anchor_X_Min(const Control_Box * other, float size);
	void	Make_Anchor_X_Max(const Control_Box * other);
	void	Make_Anchor_X_Max(const Control_Box * other, float size);
	void	Make_Anchor_X_Both(const Control_Box * other_min, const Control_Box * other_max);

	public:
	void	Make_Anchor_Y_Min(const Control_Box * other);
	void	Make_Anchor_Y_Min(const Control_Box * other, float size);
	void	Make_Anchor_Y_Max(const Control_Box * other);
	void	Make_Anchor_Y_Max(const Control_Box * other, float size);
	void	Make_Anchor_Y_Both(const Control_Box * other_min, const Control_Box * other_max);
};
};

#endif