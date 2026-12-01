#ifndef  SCENE_PARSING_HPP
# define SCENE_PARSING_HPP

# include "FileInfo.hpp"
# include "FileParsing/Variables/Float.hpp"
# include "FileParsing/Variables/Memory.hpp"

# include "FileParsing/TextCommand/Func.hpp"
# include "FileParsing/TextCommand/Loop.hpp"

namespace TextCommand { class Args; };

# include "Generics/Container/Binary.hpp"
# include "Generics/Function/Pointer.hpp"

# include "SceneObject/.hpp"
# include "SceneObject/Manager.hpp"

# include "Special/Basic3D/Display/Object.hpp"
# include "Special/Basic3D/Display/Data.hpp"

struct Light3DContext;

# include <string>

namespace NewPolyHedra { struct Pallet; };

/* .scene
	View Depth
		Near Far
		Fade
		Color (also Background Color)
*/

# include "PolyHedra/Arrangement.hpp"

struct SceneParsingData : public TextCommand::Loop
{
	SceneObject_Manager &	Manager;

	Light3DContext &	Context;

	PolyHedraArrangement	Arrangement;



	VariableMemory		Variables;

	void	Change_Variable(const TextCommand::Args & cmd_args);

	unsigned int	VertexOffset = 0;
	template<typename Type> void	ToVariable(const TextCommand::Args & cmd_args, unsigned int idx, Type & data) const
	{
		std::string str = cmd_args.ToString(idx);
		Variables.Get(str, data);
	}
	template<typename Type> Type	ToVariable(const TextCommand::Args & cmd_args, unsigned int idx) const
	{
		Type data;
		ToVariable(cmd_args, idx, data);
		return data;
	}



	SceneParsingData(SceneObject_Manager & manager, Light3DContext & context);



	void	Parse_Place(const TextCommand::Args & cmd_args);

	void	Parse_LightAmbient(const TextCommand::Args & cmd_args);
	void	Parse_LightDirectionD(const TextCommand::Args & cmd_args);
	void	Parse_LightPoint(const TextCommand::Args & cmd_args);
	void	Parse_LightSpotT(const TextCommand::Args & cmd_args);

	void	Other_Scene(const TextCommand::Args & cmd_args);
};

#endif