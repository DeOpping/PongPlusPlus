cmake_minimum_required(VERSION 3.23)

project(Pong
	VERSION 1.0.0
	DESCRIPTION "Pong made in C++"
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#
# Dependencies
#
include(FetchContent)

# Raylib
FetchContent_Declare(
	raylib
	GIT_REPOSITORY	https://github.com/raysan5/raylib.git
	GIT_TAG			6.2
)

FetchContent_MakeAvailable(raylib)

#
# Modules
#
add_subdirectory(src)