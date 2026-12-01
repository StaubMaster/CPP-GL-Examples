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

struct Light3DContext;

# include <string>

namespace NewPolyHedra { struct Pallet; };

/* .scene
	View Depth
		Near Far
		Fade
		Color (also Background Color)
*/

/* Folder ?
*/

/* PolySoma
	generic Collecting of PolyHedra with Trans3D
	Editor converts PolySoma to SceneObjects
*/

/* SceneObjects
	rename to EditorObject ?
	these Objects are for the Editor only
	in a normal Scene, these Objects should not be movable
*/

# include "PolyHedra/Arrangement.hpp"

struct SceneParsingData : public TextCommand::Loop
{
	SceneObject_Manager &	Manager;

	Light3DContext &	Context; // use SceneObject_Collection
	/* why is Context needed ?
		NewPolyHedra Managers
		LightManager
	*/
	/* what does .scene File actually give ?
		File of PolyHedra

		store that in SceneObject
		then make actual NewPolyHedra stuff later

		how to do LightManager ?
			take from LightObjects when Displaying
	*/

	PolyHedraArrangement	Arrangement;



	VariableMemory		Variables;

	void	Change_Variable(const TextCommand::Args & cmd_args);

	template<typename Type> void	ToVariable(const TextCommand::Args & cmd_args, unsigned int idx, Type & data) const;
	template<typename Type> Type	ToVariable(const TextCommand::Args & cmd_args, unsigned int idx) const
	{
		Type data;
		ToVariable(cmd_args, idx, data);
		return data;
	}



	SceneParsingData(const FileInfo & file, SceneObject_Manager & manager, Light3DContext & context);



	void	Parse_Place(const TextCommand::Args & cmd_args);

	void	Parse_LightAmbient(const TextCommand::Args & cmd_args);
	void	Parse_LightDirectionD(const TextCommand::Args & cmd_args);
	void	Parse_LightPoint(const TextCommand::Args & cmd_args);
	void	Parse_LightSpotT(const TextCommand::Args & cmd_args);

	void	Other_Scene(const TextCommand::Args & cmd_args);
};

#endif