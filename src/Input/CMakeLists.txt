add_library(Input)

target_sources(Input
	PRIVATE
		src/Input.cpp

	PUBLIC
		FILE_SET renderingHeaders
		TYPE HEADERS
		BASE_DIRS
			include
		FILES
			include/input/Input.hpp
)

#
# Dependencies
#
target_link_libraries(Input
	PRIVATE
		raylib
)