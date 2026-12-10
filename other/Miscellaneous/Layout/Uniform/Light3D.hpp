#ifndef  LAYOUT_UNIFORM_LIGHT_3D_HPP
# define LAYOUT_UNIFORM_LIGHT_3D_HPP

# include "Layout/Uniform/View3D.hpp"
# include "Graphics/Uniform/General/Buffer.hpp"

// remove this
// when a Multiform Layout is looking for Uniforms, if a name is not found,
// it should try to find it in the Shader anyway, and insert it if it is found
// mark these Uniforms, so they get deleted when the Uniform Layout is Clear()ed
class LayoutUniformLight3D : public LayoutUniformView3D
{
	public:
	Uniform::Buffer		Lights;
	public:
	LayoutUniformLight3D();
};

#endif