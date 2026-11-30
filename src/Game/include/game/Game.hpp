#pragma once

namespace pong
{
	class Game
	{
	public:
		Game() = default;
		~Game() = default;

		Game(const Game&) = delete;
		Game operator=(const Game&) = delete;

		Game(Game&&) = delete;
		Game operator=(Game&&) = delete;

		void Run();
	};
}