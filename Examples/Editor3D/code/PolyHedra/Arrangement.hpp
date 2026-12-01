#ifndef  POLYHEDRA_ARRANGEMENT_HPP
# define POLYHEDRA_ARRANGEMENT_HPP

# include "FileInfo.hpp"

# include "ValueType/Trans/3D.hpp"

class PolyHedra;
struct PolyHedraEntry;

struct PolyHedraPlacement
{
	FileInfo			File; // PolyHedraIdentifier
//	const PolyHedra *	Object = nullptr; // store Entry ?
	Trans3D				Trans;
};

# include "Generics/Container/Binary.hpp"

class PolyHedraArrangement
{
	public:
	Container::Binary<PolyHedraPlacement>	Objects;
};

#endif