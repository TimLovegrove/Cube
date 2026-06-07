//
//	CubeApplication.cpp: implementation of the CCubeApplication class.
//

//------ Include Files ------//
#include <cmath>
#include <cstdio>

#include <GLFW/glfw3.h>

#include "CubeApplication.h"

namespace
{
	const int						CUBE_DEFAULT_WIDTH		= 1024;
	const int						CUBE_DEFAULT_HEIGHT		= 768;
	const double					CUBE_DEGREES_PER_SECOND	= 50.0;
	const double					CUBE_PI					= 3.14159265358979323846;

	void Perspective( double FieldOfViewY, double Aspect, double NearPlane, double FarPlane)
	{
		const double		Top		= std::tan( FieldOfViewY * CUBE_PI / 360.0) * NearPlane;
		const double		Right	= Top * Aspect;

		glFrustum( -Right, Right, -Top, Top, NearPlane, FarPlane);
	}
}

//-----------------------------------------
//
//	CCubeApplication.
//
//-----------------------------------------
CCubeApplication::CCubeApplication()
{
	m_pWindow	= nullptr;
	m_Width		= CUBE_DEFAULT_WIDTH;
	m_Height	= CUBE_DEFAULT_HEIGHT;
}

CCubeApplication::~CCubeApplication()
{
	Shutdown();
}

//-----------------------------------------
//
//	Run.
//
//-----------------------------------------
int CCubeApplication::Run()
{
	if( !Initialise())
	{
		return 1;
	}

	while( !glfwWindowShouldClose( m_pWindow))
	{
		Render( glfwGetTime());

		glfwSwapBuffers( m_pWindow);
		glfwPollEvents();
	}

	return 0;
}

//-----------------------------------------
//
//	Initialise.
//
//-----------------------------------------
bool CCubeApplication::Initialise()
{
	if( !glfwInit())
	{
		std::fprintf( stderr, "Failed to initialise GLFW.\n");
		return false;
	}

	glfwWindowHint( GLFW_CONTEXT_VERSION_MAJOR, 2);
	glfwWindowHint( GLFW_CONTEXT_VERSION_MINOR, 1);

	m_pWindow = glfwCreateWindow( m_Width, m_Height, "cube", nullptr, nullptr);
	if( m_pWindow == nullptr)
	{
		std::fprintf( stderr, "Failed to create GLFW window.\n");
		Shutdown();
		return false;
	}

	glfwMakeContextCurrent( m_pWindow);
	glfwSetWindowUserPointer( m_pWindow, this);
	glfwSetFramebufferSizeCallback( m_pWindow, FramebufferSizeCallback);
	glfwSwapInterval( 1);

	glEnable( GL_DEPTH_TEST);
	glEnable( GL_CULL_FACE);
	glCullFace( GL_BACK);
	glClearColor( 0.06f, 0.07f, 0.09f, 1.0f);

	Resize( m_Width, m_Height);

	return true;
}

//-----------------------------------------
//
//	Shutdown.
//
//-----------------------------------------
void CCubeApplication::Shutdown()
{
	if( m_pWindow != nullptr)
	{
		glfwDestroyWindow( m_pWindow);
		m_pWindow = nullptr;
	}

	glfwTerminate();
}

//-----------------------------------------
//
//	Render.
//
//-----------------------------------------
void CCubeApplication::Render( double Time)
{
	const float		Angle = static_cast<float>( Time * CUBE_DEGREES_PER_SECOND);

	glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glMatrixMode( GL_MODELVIEW);
	glLoadIdentity();

	glTranslatef( 0.0f, 0.0f, -6.0f);
	glRotatef( Angle, 0.0f, 1.0f, 0.0f);
	glRotatef( Angle * 0.63f, 1.0f, 0.0f, 0.0f);

	DrawCube();
}

//-----------------------------------------
//
//	Resize.
//
//-----------------------------------------
void CCubeApplication::Resize( int Width, int Height)
{
	m_Width		= Width;
	m_Height	= Height > 0 ? Height : 1;

	glViewport( 0, 0, m_Width, m_Height);

	glMatrixMode( GL_PROJECTION);
	glLoadIdentity();

	Perspective( 45.0, static_cast<double>( m_Width) / static_cast<double>( m_Height), 0.1, 100.0);

	glMatrixMode( GL_MODELVIEW);
}

//-----------------------------------------
//
//	DrawCube.
//
//-----------------------------------------
void CCubeApplication::DrawCube()
{
	glBegin( GL_QUADS);

	//	Front face.
	glColor3f( 0.90f, 0.22f, 0.20f);
	glVertex3f( -1.0f, -1.0f,  1.0f);
	glVertex3f(  1.0f, -1.0f,  1.0f);
	glVertex3f(  1.0f,  1.0f,  1.0f);
	glVertex3f( -1.0f,  1.0f,  1.0f);

	//	Back face.
	glColor3f( 0.13f, 0.52f, 0.85f);
	glVertex3f(  1.0f, -1.0f, -1.0f);
	glVertex3f( -1.0f, -1.0f, -1.0f);
	glVertex3f( -1.0f,  1.0f, -1.0f);
	glVertex3f(  1.0f,  1.0f, -1.0f);

	//	Top face.
	glColor3f( 0.20f, 0.72f, 0.36f);
	glVertex3f( -1.0f,  1.0f,  1.0f);
	glVertex3f(  1.0f,  1.0f,  1.0f);
	glVertex3f(  1.0f,  1.0f, -1.0f);
	glVertex3f( -1.0f,  1.0f, -1.0f);

	//	Bottom face.
	glColor3f( 0.96f, 0.72f, 0.22f);
	glVertex3f( -1.0f, -1.0f, -1.0f);
	glVertex3f(  1.0f, -1.0f, -1.0f);
	glVertex3f(  1.0f, -1.0f,  1.0f);
	glVertex3f( -1.0f, -1.0f,  1.0f);

	//	Right face.
	glColor3f( 0.74f, 0.33f, 0.82f);
	glVertex3f(  1.0f, -1.0f,  1.0f);
	glVertex3f(  1.0f, -1.0f, -1.0f);
	glVertex3f(  1.0f,  1.0f, -1.0f);
	glVertex3f(  1.0f,  1.0f,  1.0f);

	//	Left face.
	glColor3f( 0.16f, 0.76f, 0.72f);
	glVertex3f( -1.0f, -1.0f, -1.0f);
	glVertex3f( -1.0f, -1.0f,  1.0f);
	glVertex3f( -1.0f,  1.0f,  1.0f);
	glVertex3f( -1.0f,  1.0f, -1.0f);

	glEnd();
}

//-----------------------------------------
//
//	FramebufferSizeCallback.
//
//-----------------------------------------
void CCubeApplication::FramebufferSizeCallback( GLFWwindow *pWindow, int Width, int Height)
{
	CCubeApplication		*pApplication;

	pApplication = static_cast<CCubeApplication *>( glfwGetWindowUserPointer( pWindow));
	if( pApplication != nullptr)
	{
		pApplication->Resize( Width, Height);
	}
}
