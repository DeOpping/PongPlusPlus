add_library(Game)

target_sources(Game
	PRIVATE
		src/player/Player.cpp
		src/ball/Ball.cpp
		src/Game.cpp

	PUBLIC
		FILE_SET gameHeaders
		TYPE HEADERS
		BASE_DIRS
			include
		FILES
			include/game/player/Player.hpp
			include/game/ball/Ball.hpp
			include/game/Game.hpp
)

#
# Dependencies
#
target_link_libraries(Game
	PRIVATE
		Rendering
		Input
)