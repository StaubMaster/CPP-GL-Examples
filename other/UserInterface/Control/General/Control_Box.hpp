#ifndef  UI_CONTROL_CONTROL_BOX_HPP
# define UI_CONTROL_CONTROL_BOX_HPP

//# include "Anchor2D.hpp"
# include "ValueType/_Include.hpp"

namespace UI
{
class Control_Box
{
	protected: public:
	BoxF2	SizeMargin;
	BoxF2	SizeBoarder;
	BoxF2	SizePadding;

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
	enum class EStackSizeType // AutoStacker
	{
		None, // ignore StackSize for Size
		//Min, // use StackSize as Min of Size
		//Max, // use StackSize as Max of Size
		Both, // use StackSize as Size
	};
	EStackSizeType		StackSizeXType = EStackSizeType::None;
	EStackSizeType		StackSizeYType = EStackSizeType::None;
	VectorF2			StackSize;
	private:
	virtual	void	StackSize_Update() = 0;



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

	private:
	protected:	bool			AnchorUpdateIsRequested = false;
	public:		void			AnchorUpdateRequest();
	protected:	virtual	void	AnchorUpdate();

	protected:		bool	StackUpdateIsRequested = false;
	public:			void	StackUpdateRequest();
	public:	virtual	void	StackUpdate();

	protected:
	virtual bool	MetaIs() const = 0;
	virtual BoxF2	MetaBoxCulling() const = 0;
	virtual BoxF2	MetaBoxContent() const = 0;

	public:
	BoxF2	BoxDisplay() const;
	BoxF2	BoxCulling() const;
	BoxF2	BoxContent() const;
	//BoxF2	BoxExpanse() const;



	public:
	virtual ~Control_Box() = default;
	Control_Box();
	Control_Box(const Control_Box & other) = delete;
	Control_Box & operator=(const Control_Box & other) = delete;
};
};

#endif