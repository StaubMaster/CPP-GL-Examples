#ifndef  POLYHEDRA_PLACEMENT_HPP
# define POLYHEDRA_PLACEMENT_HPP

# include "FileInfo.hpp"

# include "ValueType/Trans/3D.hpp"

struct PolyHedraPlacement
{
	FileInfo			File;
	//const PolyHedra *	Data;
	Trans3D				Trans; // Matrix ?
};

#endif