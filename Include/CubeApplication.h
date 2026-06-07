//
//	CubeApplication.h: declaration of the CCubeApplication class.
//

//!		\file		CubeApplication.h
//!		\brief		Contains the declaration for the CCubeApplication class.
//
//----------------------------------------------------------------------------------
#pragma once

struct GLFWwindow;

//!		\class		CCubeApplication
//!		\brief		Declares a small OpenGL application that renders a spinning cube.
class CCubeApplication
{
public:

									//	CCubeApplication.
									//	~~~~~~~~~~~~~~~~
									//
									//!	\details	The constructor.
									CCubeApplication();

									//	~CCubeApplication.
									//	~~~~~~~~~~~~~~~~~
									//
									//!	\details	The destructor.
									~CCubeApplication();

									//	Run.
									//	~~~~
									//
									//!	\details	Runs the cube application.
	int								Run();

private:

									//	Initialise.
									//	~~~~~~~~~~
									//
									//!	\details	Creates the window and OpenGL context.
	bool							Initialise();

									//	Shutdown.
									//	~~~~~~~~
									//
									//!	\details	Releases GLFW resources.
	void							Shutdown();

									//	Render.
									//	~~~~~~
									//
									//!	\details	Draws one frame.
	void							Render( double Time);

									//	Resize.
									//	~~~~~~
									//
									//!	\details	Updates the OpenGL viewport and projection.
	void							Resize( int Width, int Height);

									//	DrawCube.
									//	~~~~~~~~
									//
									//!	\details	Draws the cube geometry.
	void							DrawCube();

	static void						FramebufferSizeCallback( GLFWwindow *pWindow, int Width, int Height);

	GLFWwindow						*m_pWindow;
	int								m_Width;
	int								m_Height;
};
