#ifndef  CHANGE_3D_VECTOR_F_3_HPP
# define CHANGE_3D_VECTOR_F_3_HPP

# include "Change3D/General/Base.hpp"

# include "ValueType/Vector/F3.hpp"

# include "Special/TransScaleColor3D/Display/Object.hpp"
# include "Special/TransScaleColor3D/Logical/Data.hpp"

namespace Change3D
{
struct VectorF3 : public Base
{
	private:
	bool	IsVisible = false;
	public:
	bool	IndicatorsIsVisible() const override;
	void	IndicatorsShow() override;
	void	IndicatorsHide() override;

	public:
	static TransScaleColor3D::DisplayObject *		MoveAxisX_DisplayObject;
	static TransScaleColor3D::DisplayObject *		MoveAxisY_DisplayObject;
	static TransScaleColor3D::DisplayObject *		MoveAxisZ_DisplayObject;
	private:
	TransScaleColor3D::LogicalData			MoveAxisX_Data;
	TransScaleColor3D::LogicalData			MoveAxisY_Data;
	TransScaleColor3D::LogicalData			MoveAxisZ_Data;
	public:
	void	IndicatorsDisplay() override;

	private:
	void	IndicatorsUpdateColor() override;
	void	IndicatorsUpdateScale(float scale) override;
	void	IndicatorsUpdateTrans() override;

	public:
	void	IndicatorsUpdate(const View3D & view, const DisplaySize & display_size) override;

	public:
	RayHitF3	IndicatorsFind(const RayF3 & ray) override;



	private:
	::VectorF3	Origin;

	public:
	const ::VectorF3 &	Get() const;
	void				Set(const ::VectorF3 & val);

	public:
	VectorF3 &	operator=(const ::VectorF3 & val);
	operator	::VectorF3() const;



	private:
	enum class EType
	{
		//Invisible
		None, // none gray
		Other, // all gray
		Hovering_MoveAxisX,
		Hovering_MoveAxisY,
		Hovering_MoveAxisZ,
		Selected_LineX,
		Selected_LineY,
		Selected_LineZ,
		Selected_PlaneX,
		Selected_PlaneY,
		Selected_PlaneZ,
	};
	EType	Type = EType::None;

	public:
	bool	IsNone() const override;
	bool	IsHovering() const override;
	bool	IsSelected() const override;

	private:
	::VectorF3		Offset;

	private:
	void	MakeType(EType type);

	public:
	void	MakeNone() override;
	void	MakeOther() override;
	void	MakeDone() override;

	public:
	void	MakeL() override;
	void	MakeR() override;



	private:
	::VectorF3	CalculateAxis(const RayF3 & ray, const ::VectorF3 & axis) const;
	::VectorF3	CalculatePlane(const RayF3 & ray, const ::VectorF3 & axis) const;
	private:
	::VectorF3	Calculate(const RayF3 & ray) const;

	private:
	::VectorF3	Change;
	public:
	void	Update(const RayF3 & ray) override;



	public:
	~VectorF3() = default;
	VectorF3() = default;
	VectorF3(const VectorF3 & other) = delete;
	VectorF3 & operator=(const VectorF3 & other) = delete;
};
};

#endif