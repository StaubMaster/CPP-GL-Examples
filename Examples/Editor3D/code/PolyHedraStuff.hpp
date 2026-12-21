#ifndef  POLYHEDRA_STUFF_HPP
# define POLYHEDRA_STUFF_HPP

# include "PolyHedra/Manager.hpp"

# include "NewPolyHedra/Manager.hpp"
# include "NewPolyHedra/Pallet/Manager.hpp"

# include "Special/Basic3D/Manager.hpp"
# include "Special/Basic3D/Display/Object.hpp"

# include "Special/TransScaleColor3D/Manager.hpp"
# include "Special/TransScaleColor3D/Display/Object.hpp"

# include "NewPolyHedra/UserInterface/Manager.hpp"

class DirectoryInfo;
namespace Multiform { class Layout; }

struct PolyHedraStuff
{
::PolyHedraManager		Manager;

NewPolyHedra::Manager					GraphicsManager;
NewPolyHedra::PalletManager				GraphicsPallets;
NewPolyHedra::Basic3D::Manager			GraphicsBasic;
TransScaleColor3D::Manager				GraphicsTSC;
NewPolyHedra::UserInterface::Manager	GraphicsUI;

NewPolyHedra::Basic3D::DisplayObject &	DisplayObject_Basic_Take(NewPolyHedra::Pallet & pallet);
NewPolyHedra::Basic3D::DisplayObject &	DisplayObject_Basic_Take(PolyHedra & polyhedra);
NewPolyHedra::Basic3D::DisplayObject &	DisplayObject_Basic_Take(const FileInfo & file);

TransScaleColor3D::DisplayObject &	DisplayObject_TSC_Take(NewPolyHedra::Pallet & pallet);
TransScaleColor3D::DisplayObject &	DisplayObject_TSC_Take(PolyHedra & polyhedra);
TransScaleColor3D::DisplayObject &	DisplayObject_TSC_Take(const FileInfo & file);

PolyHedraStuff();

void	GraphicsMedia(const DirectoryInfo & media_dir, Multiform::Layout & layout);

void	GraphicsBasic_Draw();
void	GraphicsTSC_Draw();
void	GraphicsUI_Draw();
};

#endif