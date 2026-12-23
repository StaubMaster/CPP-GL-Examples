#include <iostream>

#include "ValueType/Vector/F3.hpp"
#include "ValueType/EulerAngle3D.hpp"
#include "ValueType/Trans/3D.hpp"

#include "ValueType/Vector/F4.hpp"

#include "View/3D.hpp"

#include "OpenGL.hpp"
#include "OpenGLEnums.hpp"
#include <GLFW/glfw3.h>

#include "ValueGen/Random.hpp"

#include "Display/DisplaySize.hpp"

#include "ValueType/Matrix/2x2.hpp"
#include "ValueType/Matrix/3x3.hpp"
#include "ValueType/Matrix/4x4.hpp"

#include "ValueType/_Show.hpp"
#include <iostream>

/* Website
	Project		win = var0 + (var1 * proj + 1) / 2
	unProject	proj = (2 * win - var0) / var1 - 1

	win = var0 + (var1 * proj + 1) / 2
	win - var0 = (var1 * proj + 1) / 2
	(win - var0) * 2 = var1 * proj + 1
	((win - var0) * 2) - 1 = var1 * proj
	(((win - var0) * 2) - 1) / var1 = proj

	proj = (2 * win - var0) / var1 - 1
	proj + 1 = (2 * win - var0) / var1
	(proj + 1) * var1 = 2 * win - var0
	((proj + 1) * var1) + var0 = 2 * win
	(((proj + 1) * var1) + var0) / 2 = win
*/
__attribute__((unused)) static void Log_Matrix(const Matrix4x4 & matrix)
{
	std::cout << "matrix {\n";
	std::cout << "[ " << matrix.Data[0][0] << " , " << matrix.Data[1][0] << " , " << matrix.Data[2][0] << " , " << matrix.Data[3][0] << " ]\n";
	std::cout << "[ " << matrix.Data[0][1] << " , " << matrix.Data[1][1] << " , " << matrix.Data[2][1] << " , " << matrix.Data[3][1] << " ]\n";
	std::cout << "[ " << matrix.Data[0][2] << " , " << matrix.Data[1][2] << " , " << matrix.Data[2][2] << " , " << matrix.Data[3][2] << " ]\n";
	std::cout << "[ " << matrix.Data[0][3] << " , " << matrix.Data[1][3] << " , " << matrix.Data[2][3] << " , " << matrix.Data[3][3] << " ]\n";
	std::cout << "} det " << matrix.Determinant() << '\n';
}
__attribute__((unused)) static void Matrix_Determinant()
{
	Matrix4x4 matrix(
		+0.749993 , +0.000773 , -0.004123 , -0.004123,
		-0.000621 , +0.999911 , -0.013345 , -0.013345,
		+0.003084 , +0.013348 , +0.999902 , +0.999902,
		+0.187995 , -0.479376 , -0.453008 , -0.453008
	);
	{
		std::cout << "Matrix2x2\n";
		Matrix2x2 mat(
			matrix.Data[0][0], matrix.Data[1][0],
			matrix.Data[0][1], matrix.Data[1][1]
		);
		{
			float det_pls = 0.0f;
			det_pls += mat.Data[0][0] * mat.Data[1][1];

			float det_mns = 0.0f;
			det_mns += mat.Data[1][0] * mat.Data[0][1];

			std::cout << "det+ " << det_pls << '\n';
			std::cout << "det- " << det_mns << '\n';
			std::cout << "det  " << (det_pls - det_mns) << '\n';
		}
		{
			
		}
		std::cout << '\n';
	}
	{
		std::cout << "Matrix3x3\n";
		Matrix3x3 mat(
			matrix.Data[0][0], matrix.Data[1][0], matrix.Data[2][0],
			matrix.Data[0][1], matrix.Data[1][1], matrix.Data[2][1],
			matrix.Data[0][2], matrix.Data[1][2], matrix.Data[2][2]
		);
		{
			float det_pls = 0.0f;
			det_pls += mat.Data[0][0] * mat.Data[1][1] * mat.Data[2][2];
			det_pls += mat.Data[1][0] * mat.Data[2][1] * mat.Data[0][2];
			det_pls += mat.Data[2][0] * mat.Data[0][1] * mat.Data[1][2];

			float det_mns = 0.0f;
			det_mns += mat.Data[2][0] * mat.Data[1][1] * mat.Data[0][2];
			det_mns += mat.Data[1][0] * mat.Data[0][1] * mat.Data[2][2];
			det_mns += mat.Data[0][0] * mat.Data[2][1] * mat.Data[1][2];

			std::cout << "det+ " << det_pls << '\n';
			std::cout << "det- " << det_mns << '\n';
			std::cout << "det  " << (det_pls - det_mns) << '\n';
		}
		std::cout << '\n';
	}
	{
		std::cout << "Matrix4x4\n";
		std::cout << '\n';
	}
}
__attribute__((unused)) static void Matrix_Inversions()
{
	Matrix4x4 matrix(
		+0.749993 , +0.000773 , -0.004123 , -0.004123,
		-0.000621 , +0.999911 , -0.013345 , -0.013345,
		+0.003084 , +0.013348 , +0.999902 , +0.999902,
		+0.187995 , -0.479376 , -0.453008 , -0.453008
	); // not invertible ?

	Matrix4x4 matrix_temp = matrix;
	Matrix4x4 matrix_inverse = Matrix4x4::Identity();

	std::cout << '\n';
	Log_Matrix(matrix);
	Log_Matrix(matrix_inverse);

	{
		float det_pls = 0.0f;
		det_pls += matrix.Data[0][0] * matrix.Data[1][1] * matrix.Data[2][2] * matrix.Data[3][3];
		det_pls += matrix.Data[1][0] * matrix.Data[2][1] * matrix.Data[3][2] * matrix.Data[0][3];
		det_pls += matrix.Data[2][0] * matrix.Data[3][1] * matrix.Data[0][2] * matrix.Data[1][3];
		det_pls += matrix.Data[3][0] * matrix.Data[0][1] * matrix.Data[1][2] * matrix.Data[2][3];

		float det_mns = 0.0f;
		det_mns += matrix.Data[3][0] * matrix.Data[2][1] * matrix.Data[1][2] * matrix.Data[0][3];
		det_mns += matrix.Data[2][0] * matrix.Data[1][1] * matrix.Data[0][2] * matrix.Data[3][3];
		det_mns += matrix.Data[1][0] * matrix.Data[0][1] * matrix.Data[3][2] * matrix.Data[2][3];
		det_mns += matrix.Data[0][0] * matrix.Data[3][1] * matrix.Data[2][2] * matrix.Data[1][3];

		std::cout << "det+ " << det_pls << '\n';
		std::cout << "det- " << det_mns << '\n';
		std::cout << "det  " << (det_pls - det_mns) << '\n';
	}
	{
		for (unsigned int n = 0; n < 4; n++)
		{
			for (unsigned int y = 0; y < 4; y++)
			{
				if (y == n) { continue; }
				float factor = matrix.Data[n][y] / matrix.Data[n][n];
				//std::cout << n << ' ' << y << ' ' << matrix.Data[n][n] << ' ' << factor << '\n';
				for (unsigned int x = 0; x < 4; x++)
				{
					matrix.Data[x][y] = matrix.Data[x][y] - (matrix.Data[x][n] * factor);
					matrix_inverse.Data[x][y] = matrix_inverse.Data[x][y] - (matrix_inverse.Data[x][n] * factor);
				}
			}
		}
		/*for (unsigned int y = 0; y < 4; y++)
		{
			float factor = matrix.Data[y][y];
			for (unsigned int x = 0; x < 4; x++)
			{
				matrix.Data[x][y] = matrix.Data[x][y] / factor;
				matrix_inverse.Data[x][y] = matrix_inverse.Data[x][y] / factor;
			}
		}*/
	}
	//matrix_inverse = matrix.Inverse();

	//std::cout << '\n';
	//Log_Matrix(matrix);
	//Log_Matrix(matrix_inverse);

	//VectorF4 vec0(1, 2, 3, 4);
	//VectorF4 vec1 = vec0 * matrix_temp;
	//VectorF4 vec2 = vec1 * matrix_inverse;
	//std::cout << "vec0 " << vec0 << '\n';
	//std::cout << "vec1 " << vec1 << '\n';
	//std::cout << "vec2 " << vec2 << '\n';
}

__attribute__((unused)) static VectorF3 Random_VectorF3()
{
	return VectorF3(
		Random::Float01Ex(),
		Random::Float01Ex(),
		Random::Float01Ex()
	);
}
__attribute__((unused)) static EulerAngle3D Random_EulerAngle3D()
{
	return EulerAngle3D::Degrees(
		Random::Float01Ex(),
		Random::Float01Ex(),
		Random::Float01Ex()
	);
}
__attribute__((unused)) static Trans3D Random_Trans3D()
{
	return Trans3D(
		Random_VectorF3(),
		Random_EulerAngle3D()
	);
}

__attribute__((unused)) static VectorF4 ToVectorF4(const VectorF3 & vec)
{
	return VectorF4(vec.X, vec.Y, vec.Z, 1.0f);
}
__attribute__((unused)) static VectorF3 ToVectorF3(const VectorF4 & vec)
{
	return VectorF3(vec.X, vec.Y, vec.Z);
}

__attribute__((unused)) static void Project(
	const View3D & view,
	const Trans3D & trans,
	const DisplaySize & size,
	VectorF3 obj
)
{
	std::cout << '\n';

	float fov_factor = 1.0f / (view.FOV / 2.0f).Tan();
	Matrix4x4 matrix_trans = Matrix4x4::TransformForward(trans);
	Matrix4x4 matrix_project(
		fov_factor * size.Ratio.Value.X, 0, 0, 0,
		0, fov_factor * size.Ratio.Value.Y, 0, 0,
		0, 0, 1, 0,
		0, 0, 1, 0
	);
	Matrix4x4 matrix_view_proj = matrix_project * view.Matrix;
	Matrix4x4 matrix = matrix_view_proj * matrix_trans;

	std::cout << "obj_: " << obj << '\n';

		VectorF3 proj;
		{
			VectorF3 temp3 = obj;
			VectorF4 temp4;

			temp3 = trans.forward(temp3);
			temp3 = view.Trans.reverse(temp3);
			temp4 = VectorF4(
				temp3.X * fov_factor * size.Ratio.Value.X,
				temp3.Y * fov_factor * size.Ratio.Value.Y,
				temp3.Z,
				temp3.Z
			);

			std::cout << "proj0: " << temp4 << '\n';
		}
		{
			VectorF3 temp3 = obj;
			VectorF4 temp4;

			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * matrix_trans;
			temp3 = ToVectorF3(temp4);

			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * view.Matrix;
			temp3 = ToVectorF3(temp4);

			temp4 = VectorF4(
				temp3.X * fov_factor * size.Ratio.Value.X,
				temp3.Y * fov_factor * size.Ratio.Value.Y,
				temp3.Z,
				temp3.Z
			);

			std::cout << "proj1: " << temp4 << '\n';

			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * matrix_project;

			std::cout << "proj2: " << temp4 << '\n';
		}
		{
			VectorF3 temp3 = obj;
			VectorF4 temp4;

			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * matrix_trans;
			temp3 = ToVectorF3(temp4);

			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * matrix_view_proj;
			temp3 = ToVectorF3(temp4);

			std::cout << "proj3: " << temp4 << '\n';
		}
		{
			VectorF3 temp3 = obj;
			VectorF4 temp4;

			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * matrix_trans * matrix_view_proj;
			temp3 = ToVectorF3(temp4);

			std::cout << "proj4: " << temp4 << '\n';
			proj = temp3;
		}
		{
			VectorF3 temp3 = obj;
			VectorF4 temp4;

			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * matrix;
			temp3 = ToVectorF3(temp4);

			std::cout << "proj5: " << temp4 << '\n';
		}

		VectorF3 win;
		{
			VectorF3 temp3;
			temp3.X = (size.Buffer.Full.X * proj.X + 1.0f) / 2.0f;
			temp3.Y = (size.Buffer.Full.Y * proj.Y + 1.0f) / 2.0f;
			temp3.Z = (proj.Z + 1) / 2.0f;
			std::cout << "win0: " << temp3 << '\n';
		}
		{
			VectorF2 temp2 = VectorF2(proj.X, proj.Y);
			temp2 = temp2 * size.Buffer.Full;

			VectorF3 temp3 = VectorF3(temp2.X, temp2.Y, proj.Z);
			temp3 = (temp3 + 1.0f) / 2.0f;
			std::cout << "win1: " << temp3 << '\n';
			win = temp3;
		}

		{
			VectorF3 temp3;
			temp3.X = ((2.0f * win.X) / size.Buffer.Full.X) - 1.0f;
			temp3.Y = ((2.0f * win.Y) / size.Buffer.Full.Y) - 1.0f;
			temp3.Z = (2.0f * win.Z) - 1.0f;
			std::cout << "proj0: " << temp3 << '\n';
		}
		{
			VectorF3 temp3 = win;
			temp3 = (temp3 * 2.0f) - 1.0f;
			VectorF2 temp2 = VectorF2(temp3.X, temp3.Y);
			temp2 = temp2 / size.Buffer.Full;
			temp3 = VectorF3(temp2.X, temp2.Y, temp3.Z);
			std::cout << "proj1: " << temp3 << '\n';
			proj = temp3;
		}

		Matrix4x4 matrix_inverse = matrix.Inverse();
		Log_Matrix(matrix);
		Log_Matrix(matrix_inverse);

		{
			VectorF3 temp3 = proj;
			VectorF4 temp4;
		
			temp4 = ToVectorF4(temp3);
			temp4 = temp4 * matrix_inverse;
			temp3 = ToVectorF3(temp4);
		
			std::cout << "obj0: " << temp4 << '\n';
		}
}
__attribute__((unused)) static void ProjectRandom()
{
	View3D view;
	view.Trans = Random_Trans3D();
	view.MatrixUpdate();
	view.FOV = Angle::Degrees(90);

	Trans3D trans = Random_Trans3D();
	DisplaySize size(VectorF2(640, 480), VectorF2(640, 480));

	Project(
		view,
		trans,
		size,
		Random_VectorF3()
	);
}

int main()
{
	/*for (unsigned int i = 0; i < 16; i++)
	{
		ProjectRandom();
	}*/

	Matrix_Determinant();
	//Matrix_Inversions();

	return 0;
}
