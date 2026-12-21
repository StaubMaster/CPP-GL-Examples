#include "ViewStuff.hpp"

#include "FrameData.hpp"
#include "FrameTime.hpp"

#include "User/KeyBoard/KeyStateManager.hpp"
#include "User/KeyBoard/Keys.hpp"
#include "User/Haptic/State.hpp"
#include "User/CursorManager.hpp"

#include "Display/DisplayPosition.hpp"



ViewStuff::ViewStuff()
	: View3D()
	//, ViewMultiformMatrix("View")
	//, ViewMultiformDepth("Depth")
	//, ViewMultiformFOV("FOV")
	, NewUniform_Matrix("View")
	, NewUniform_Depth("Depth")
	, NewUniform_FOV("FOV")
{ }



void ViewStuff::Init(ColorF4 color)
{
	Trans = Trans3D();
	Depth = ::Depth(
		DepthFactors(0.1f, 400.0f),
		RangeF(0.0f, 1.0f),
		color
	);
	FOV = Angle::Degrees(90);

	NewUniform_Depth.Assign(Depth);
	NewUniform_FOV.Assign(FOV);
}
void ViewStuff::Update(FrameData frame_data)
{
	if (frame_data.Keys[Keys::Tab] == HapticState::Press) { frame_data.Cursor.ModeToggle(); }

	if (frame_data.Cursor.ModeIsLocked())
	{
		float speed = 20;
		if (frame_data.Keys[Keys::LeftControl].State == HapticState::Down)
		{
			speed *= 10;
		}
		float sensitivity = 0.05f;
		Trans3D trans = frame_data.MoveSpinFromKeysCursor();
		trans.Position *= speed;
		trans.Rotation *= FOV.ToRadians() * sensitivity;
		trans.Position *= frame_data.Time.Delta;
		trans.Rotation *= frame_data.Time.Delta;
		ChangeAbsoluteFlatY(trans);
	}

	if (!frame_data.Cursor.ModeIsLocked())
	{
		RayUpdate(frame_data.Cursor.DisplayPosition().ToNormalRel(frame_data.Size));
	}
	else
	{
		RayUpdate(VectorF2(0, 0));
	}

	//Offset.Z = 16;
	MatrixUpdate();
}
