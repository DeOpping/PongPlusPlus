add_library(Rendering)

target_sources(Rendering
	PRIVATE
		src/Renderer.cpp
		src/window/Window.cpp

	PUBLIC
		FILE_SET renderingHeaders
		TYPE HEADERS
		BASE_DIRS
			include
		FILES
			include/rendering/Renderer.hpp
			include/rendering/window/Window.hpp
)

#
# Dependencies
#
target_link_libraries(Rendering
	PRIVATE
		raylib
)