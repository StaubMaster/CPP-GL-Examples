#include <iostream>
#include <sstream>
#include <exception>

//#include "OpenGL.hpp"
#include "Debug.hpp"

#include "DirectoryInfo.hpp"

#include "Window.hpp"
#include "Context.hpp"
#include "FrameData.hpp"

#include "Generics/Container/Array.hpp"

#define SHOW_MAIN_INFO

static const char * arg_or_null(int argc, char * argv[], int idx)
{
	if (idx < argc)
	{
		return argv[idx];
	}
	return nullptr;
}

static void init_DebugFile(const char * name)
{
	DirectoryInfo log_dir("./logs/");
	if (!log_dir.Exists())
	{
		log_dir.Create();
		// Create() creates this directory. no Parents. throws error if didnt work
		// CanCreate() checks if this directory can be created
		// TryCreate() trys to create this directory. return false if didnt work
		// CreateRecursive()
		// same with Delete ?
		// same with Files
		// make some of these part of FileSystemInfo
		// Create should recursively create by default
		// make the others CreateThis ?
		// when do I ever only want to create this current File, with no Parent diectorys ?
	}
	Debug::NewFileInDir(log_dir);

	if (name != nullptr)
	{
		Debug::Log << name << Debug::Done;
	}
	else
	{
		Debug::Log << "Unknown File Name" << Debug::Done;
	}
}

// isolate Files that actually Exist ?
static Container::Array<FileInfo> main_args_to_FileInfo(int argc, char * argv[])
{
	argc--;
	if (argc <= 0)
	{
		return Container::Array<FileInfo>();
	}
	Container::Array<FileInfo> files(argc);
	for (int i = 0; i < argc; i++)
	{
		files[i] = FileInfo(argv[i + 1]);
	}
	return files;
}

static void GL_Default()
{
	GL::Enable(GL::Capability::CullFace);
	GL::CullFace(GL::Side::Back);
	GL::FrontFace(GL::FrontSide::Cw);

	GL::Enable(GL::Capability::DepthTest);
	GL::DepthMask(true);
	GL::DepthFunc(GL::Comparison::Less);
	GL::DepthRange(0, 1);
	GL::ClearDepth(1.0f);
}

static void Callbacks_Assign(
	Window & window,
	KeyStateManager & keys,
	MouseButtonStateManager & mousebuttons,
	CursorManager & cursor,
	Editor3DContext & context
)
{
	window.CallBack_Resize.Assign(&context, &Editor3DContext::ResizeFunc);

	window.CallBack_Key.Assign(&keys, &KeyStateManager::UpdateKey);
	window.CallBack_Text.Assign(&keys, &KeyStateManager::UpdateText);
	window.CallBack_MouseButton.Assign(&mousebuttons, &MouseButtonStateManager::UpdateMouseButton);
	window.CallBack_MouseMove.Assign(&mousebuttons, &MouseButtonStateManager::UpdateMouseMove);
	window.CallBack_Scroll.Assign(&mousebuttons, &MouseButtonStateManager::UpdateScroll);

	keys.CallBack_KeyEvent.Assign(&context, &Editor3DContext::KeyFunc);
	keys.CallBack_TextEvent.Assign(&context, &Editor3DContext::TextFunc);

	mousebuttons.Callback_MouseButtonEvent.Assign(&context, &Editor3DContext::MouseButtonFunc);
	mousebuttons.Callback_MouseMoveEvent.Assign(&context, &Editor3DContext::MouseMoveFunc);
	mousebuttons.Callback_MouseDragEvent.Assign(&context, &Editor3DContext::MouseDragFunc);
	mousebuttons.Callback_ScrollEvent.Assign(&context, &Editor3DContext::ScrollFunc);

	(void)cursor;
}
static void RunLoop(
	Window & window,
	KeyStateManager & keys,
	MouseButtonStateManager & mousebuttons,
	CursorManager & cursor,
	Editor3DContext & context
)
{
	try
	{
		GL_Default();
		context.Init();
		window.UpdateSize();
		window.FrameTime.TimeNow = glfwGetTime();
		window.LoopIsDone = false;

		Debug::Log << "Window Loop ..." << Debug::Done;
		std::cout << "Window Loop ..." << '\n';
		while (!window.LoopIsDone)
		{
			if (window.FrameTime.Update(glfwGetTime())) // use chrono
			{
				keys.Tick();
				mousebuttons.Tick();
				mousebuttons.Pos = cursor.DisplayPosition();
				glfwPollEvents();

				context.Frame(FrameData(
					window.Size,
					keys,
					mousebuttons,
					cursor,
					window.FrameTime
				));
				glfwSwapBuffers(window.glfw_window); // put in Window

				if (cursor.ModeIsLocked())
				{
					cursor.SetPosition(VectorF2(0, 0));
				}
			}
			if (glfwWindowShouldClose(window.glfw_window)) // put in Window
			{
				window.LoopIsDone = true;
			}
		}
		Debug::Log << "Window Loop done" << Debug::Done;
		std::cout << "Window Loop done" << '\n';
	}
	catch (std::exception & ex)	{ std::cerr << "Window Exception: " << ex.what() << '\n'; }
	catch (std::string & str)	{ std::cerr << "Window Exception: std::string: "<< str << '\n'; }
	catch (const char * str)	{ std::cerr << "Window Exception: const char *: "<< str << '\n'; }
	catch (...)					{ std::cerr << "Winwow Exception: unknown\n"; }

	context.Free();
}

struct GLFW_Init_Failed : public std::exception
{
	public: const char * what() const noexcept
	{
		return "glfwInit() failed";
	}
};

int main(int argc, char * argv[])
{
#ifdef SHOW_MAIN_INFO
	std::cout << "int main\n";
	std::cout << "(\n";
	for (int i = 0; i < argc; i++)
	{
		std::cout << "  " << '"' << argv[i] << '"' << '\n';
	}
	std::cout << ")\n";
#endif

	int ret = -1;

	init_DebugFile(arg_or_null(argc, argv, 0));

	try
	{
		Container::Array<FileInfo> files = main_args_to_FileInfo(argc, argv);
		// arguments could be non Files

		if (glfwInit() == 0) { throw GLFW_Init_Failed(); }

		{
			Window						window;
			KeyStateManager				keys;
			MouseButtonStateManager		mousebuttons;
			CursorManager				cursor(window);
			window.Create();
			cursor.Create(DirectoryInfo("../../media/"));
			{
				Editor3DContext context(window, cursor, files);
				Callbacks_Assign(
					window,
					keys,
					mousebuttons,
					cursor,
					context
				);
				RunLoop(
					window,
					keys,
					mousebuttons,
					cursor,
					context
				);
			}
			cursor.Delete();
			window.Delete();
		}
		ret = 0;
	}
	catch (std::exception & ex)
	{
		Debug::Log << "Main Exception: " << ex.what() << Debug::Done;
		std::cerr << "Main Exception: " << ex.what() << '\n';
	}
	catch (const char * str)
	{
		Debug::Log << "Main Exception: " << str << Debug::Done;
		std::cerr << "Main Exception: " << str << '\n';
	}
	catch (...)
	{
		Debug::Log << "Main Exception: " << "Unknown Type" << Debug::Done;
		std::cerr << "Main Exception: " << "Unknown Type" << '\n';
	}
	glfwTerminate();

#ifdef SHOW_MAIN_INFO
	Debug::Log << "int main() return " << ret << Debug::Done;
	std::cout << "int main() return " << ret << '\n';
#endif

	return ret;
}
