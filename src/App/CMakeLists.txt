add_executable(App)

target_sources(App
	PRIVATE
		src/main.cpp
)

target_link_libraries(App
	PRIVATE
		Game
)