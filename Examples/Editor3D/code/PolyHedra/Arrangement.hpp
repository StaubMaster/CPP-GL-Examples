#ifndef  POLYHEDRA_ARRANGEMENT_HPP
# define POLYHEDRA_ARRANGEMENT_HPP

# include "PolyHedra/Placement.hpp"

# include "Generics/Container/Binary.hpp"

struct PolyHedraArrangement
{
	PolyHedraArrangement *						Parent = nullptr;
	Container::Binary<PolyHedraArrangement *>	Children;

	Container::Binary<PolyHedraPlacement>		Placements;
};

#endif