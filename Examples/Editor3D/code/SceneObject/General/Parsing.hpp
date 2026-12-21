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
# include "SceneObject/General/Manager.hpp"

# include "Special/Basic3D/Display/Object.hpp"
# include "Special/Basic3D/Display/Data.hpp"

struct Editor3DContext;

# include <string>

namespace NewPolyHedra { struct Pallet; };

/* .scene
	View Depth
		Near Far
		Fade
		Color (also Background Color)
*/

/* Hierarchy
	"place" places the active Arrangement
	when creating a new Arrangement
		that one becomes the active Arrangement
		it is made a Child of the last active Arrangement
	command to indicate the Arrangement is done
		will make the active Arrangement the parent
		error if there is no parent
*/

# include "PolyHedra/Arrangement.hpp"

struct SceneParsingData : public TextCommand::Loop
{
	SceneObject_Manager &	Manager;
	PolyHedraArrangement *	Arrangement = nullptr;
	Editor3DContext &		Context;



	VariableMemory		Variables;

	//template<typename Type> const Type &	ToVariable(const TextCommand::Args & cmd_args, unsigned int idx) const
	template<typename Type> Type	ToVariable(const TextCommand::Args & cmd_args, unsigned int idx) const
	{
		return Variables.Ref<Type>(cmd_args.ToString(idx));
	}

	void	Change_Variable(const TextCommand::Args & cmd_args);

	unsigned int	VertexOffset = 0;



	SceneParsingData(SceneObject_Manager & manager, Editor3DContext & context);



	void	Parse_Arrange_New(const TextCommand::Args & cmd_args);
	void	Parse_Arrange_Put(const TextCommand::Args & cmd_args);
	void	Parse_Arrange_Done(const TextCommand::Args & cmd_args);

	void	Parse_LightAmbient(const TextCommand::Args & cmd_args);
	void	Parse_LightDirectionD(const TextCommand::Args & cmd_args);
	void	Parse_LightPoint(const TextCommand::Args & cmd_args);
	void	Parse_LightSpotT(const TextCommand::Args & cmd_args);

	void	Other_Scene(const TextCommand::Args & cmd_args);
};

#endif