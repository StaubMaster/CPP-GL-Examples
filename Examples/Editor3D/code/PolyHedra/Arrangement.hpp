#ifndef  POLYHEDRA_ARRANGEMENT_HPP
# define POLYHEDRA_ARRANGEMENT_HPP

# include "PolyHedra/Placement.hpp"

# include "Generics/Container/Binary.hpp"

struct PolyHedraArrangement
{
	Container::Binary<PolyHedraPlacement>	Objects;
};

#endif