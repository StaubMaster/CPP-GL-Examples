#include "PolyHedraStuff.hpp"



NewPolyHedra::Basic3D::DisplayObject & PolyHedraStuff::DisplayObject_Basic_Take(NewPolyHedra::Pallet & pallet)
{
	return GraphicsBasic.DisplayManager().Take(pallet);
}
NewPolyHedra::Basic3D::DisplayObject & PolyHedraStuff::DisplayObject_Basic_Take(PolyHedra & polyhedra)
{
	return DisplayObject_Basic_Take(GraphicsPallets.Take(polyhedra));
}
NewPolyHedra::Basic3D::DisplayObject & PolyHedraStuff::DisplayObject_Basic_Take(const FileInfo & file)
{
	return DisplayObject_Basic_Take(*Manager.Take_Data(file));
}

TransScaleColor3D::DisplayObject & PolyHedraStuff::DisplayObject_TSC_Take(NewPolyHedra::Pallet & pallet)
{
	return GraphicsTSC.DisplayManager().Take(pallet);
}
TransScaleColor3D::DisplayObject & PolyHedraStuff::DisplayObject_TSC_Take(PolyHedra & polyhedra)
{
	return DisplayObject_TSC_Take(GraphicsPallets.Take(polyhedra));
}
TransScaleColor3D::DisplayObject & PolyHedraStuff::DisplayObject_TSC_Take(const FileInfo & file)
{
	return DisplayObject_TSC_Take(*Manager.Take_Data(file));
}



PolyHedraStuff::PolyHedraStuff()
{
	GraphicsManager.PalletManager = &GraphicsPallets;
	GraphicsManager.BaseManagers.Insert(&GraphicsBasic);
	GraphicsManager.BaseManagers.Insert(&GraphicsTSC);
	GraphicsManager.BaseManagers.Insert(&GraphicsUI);
}



#include "NewPolyHedra/Init/Basic3D.hpp"
#include "NewPolyHedra/Init/TransScaleColor3D.hpp"
#include "NewPolyHedra/UserInterface/Init.hpp"
void PolyHedraStuff::GraphicsMedia(const DirectoryInfo & media_dir, Multiform::Layout & layout)
{
	      NewPolyHedra::Basic3D::ChangeMedia(media_dir, layout, GraphicsBasic.DisplayManager());
	          TransScaleColor3D::ChangeMedia(media_dir, layout, GraphicsTSC.DisplayManager());
	NewPolyHedra::UserInterface::ChangeMedia(media_dir, layout, GraphicsUI.DisplayManager());
}



void PolyHedraStuff::GraphicsBasic_Draw()
{
	GL::Enable(GL::Capability::DepthTest);
	GL::Enable(GL::Capability::CullFace);
	GraphicsBasic.GraphicsDrawFull();
	GraphicsBasic.GraphicsDrawWire();
}
void PolyHedraStuff::GraphicsTSC_Draw()
{
	GL::Clear(GL::ClearMask::DepthBufferBit);
	GraphicsTSC.GraphicsDrawFull();
	GraphicsTSC.GraphicsDrawWire();
}
void PolyHedraStuff::GraphicsUI_Draw()
{
	GL::Clear(GL::ClearMask::DepthBufferBit);
	GL::Enable(GL::Capability::DepthTest);
	GL::Enable(GL::Capability::CullFace);
	GraphicsUI.GraphicsDrawFull();
	GraphicsUI.GraphicsDrawWire();
}
