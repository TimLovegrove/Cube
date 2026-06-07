#
#	cube/CMakeLists.txt  --  Builds the cube application.
#
#	This project creates a small cross-platform OpenGL application that displays
#	a spinning cube. It uses GLFW for window creation and input handling.
#
#		cmake -S . -B build
#		cmake --build build
#
#-------------------------------------------------------------------------------

cmake_minimum_required( VERSION 3.20)

project( cube
	VERSION 1.0.0
	LANGUAGES CXX
)


#---------------------------------------
#
#	Compiler settings.
#
#---------------------------------------

set( CMAKE_CXX_STANDARD 17)
set( CMAKE_CXX_STANDARD_REQUIRED ON)
set( CMAKE_CXX_EXTENSIONS OFF)


#---------------------------------------
#
#	Source and header files.
#
#---------------------------------------

file( GLOB CUBE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file( GLOB CUBE_PUBLIC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.h")


#---------------------------------------
#
#	Dependencies.
#
#---------------------------------------

find_package( OpenGL REQUIRED)
find_package( glfw3 CONFIG QUIET)

if( NOT glfw3_FOUND)

	include( FetchContent)

	FetchContent_Declare(
		glfw
		GIT_REPOSITORY https://github.com/glfw/glfw.git
		GIT_TAG 3.4
	)

	set( GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
	set( GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
	set( GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
	set( GLFW_INSTALL OFF CACHE BOOL "" FORCE)

	FetchContent_MakeAvailable( glfw)

endif()


#---------------------------------------
#
#	Create the application.
#
#---------------------------------------

add_executable( cube
	${CUBE_SOURCES}
	${CUBE_PUBLIC_HEADERS}
)


#---------------------------------------
#
#	Include directories.
#
#---------------------------------------

target_include_directories( cube
	PRIVATE
		"${CMAKE_CURRENT_SOURCE_DIR}/Include"
		"${CMAKE_CURRENT_SOURCE_DIR}"
)


#---------------------------------------
#
#	Link libraries.
#
#---------------------------------------

target_link_libraries( cube
	PRIVATE
		OpenGL::GL
		glfw
)


#---------------------------------------
#
#	Warnings.
#
#---------------------------------------

if( MSVC)

	target_compile_options( cube PRIVATE /W4)

else()

	target_compile_options( cube PRIVATE -Wall -Wextra -pedantic)

endif()
