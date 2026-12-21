#ifndef  VIEW_STUFF_HPP
# define VIEW_STUFF_HPP

# include "View/3D.hpp"

# include "Graphics/NewUniform/Matrix4x4.hpp"
# include "Graphics/NewUniform/Depth.hpp"
# include "Graphics/NewUniform/Angle.hpp"

struct ColorF4;
struct FrameData;

struct ViewStuff : public View3D
{
	//View3D	View;
	//Multiform::Matrix4x4	ViewMultiformMatrix;
	//Multiform::Depth		ViewMultiformDepth;
	//Multiform::Angle		ViewMultiformFOV;
	NewUniform::Matrix4x4	NewUniform_Matrix;
	NewUniform::Depth		NewUniform_Depth;
	NewUniform::Angle		NewUniform_FOV;
	ViewStuff();
	void	Init(ColorF4 color);
	void	Update(FrameData frame_data);
};

#endif