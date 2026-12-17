#ifndef  LIGHT_MANAGER_HPP
# define LIGHT_MANAGER_HPP

# include "ValueType/Light/Base.hpp"
# include "ValueType/Light/Direction.hpp"
# include "ValueType/Light/Point.hpp"
# include "ValueType/Light/Spot.hpp"

# include "Graphics/Buffer/Uniform.hpp"
//# include "Graphics/Uniform/General/Buffer.hpp"
//# include "Graphics/Multiform/General/Buffer.hpp"
# include "Graphics/NewUniform/General/Buffer.hpp"

struct LightBufferData;

/* split
have 4 Containers, no limit
do Graphics stuff here as well
so 4 Bindings and 4 Uniform Buffers
*/
struct LightManager
{
	static const unsigned int	Ambient_Limit = 1;
	static const unsigned int	Solar_Limit = 1;
	static const unsigned int	Point_Limit = 1;
	static const unsigned int	Spot_Limit = 4;

	unsigned int	Ambient_Count = 0;
	unsigned int	Solar_Count = 0;
	unsigned int	Point_Count = 0;
	unsigned int	Spot_Count = 0;

	LightBase		Ambient;
	LightDirection	Solar;
	LightPoint		Point_Array[Point_Limit];
	LightSpot		Spot_Array[Spot_Limit];

	void	Clear();

	LightBase *			TakeAmbient();
	LightDirection *	TakeDirection();
	LightPoint *		TakePoint();
	LightSpot *			TakeSpot();

	LightBufferData		ToBufferData() const;



	GL::BlockBinding		Binding;

	::Buffer::Uniform		Buffer;

	//::Multiform::Buffer		Multiform;
	::NewUniform::Buffer		Uniform;

	void	GraphicsCreate();
	void	GraphicsDelete();
	void	GraphicsInit();
	void	GraphicsBind();

	LightManager();
};

#endif