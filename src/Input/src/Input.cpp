#include "input/Input.hpp"

#include <raylib.h>

#include <unordered_map>
#include <vector>

namespace pong::input
{
	namespace
	{
		using InputMap = std::unordered_map<
			InputAction,
			std::vector<int>
		>;

		InputMap INPUT_MAP = {
			{
				InputAction::P1_MOVE_UP,
				std::vector<int>{ KEY_W }
			},
			{
				InputAction::P1_MOVE_DOWN,
				std::vector<int>{ KEY_S }
			},
			{
				InputAction::P2_MOVE_UP,
				std::vector<int>{ KEY_UP }
			},
			{
				InputAction::P2_MOVE_DOWN,
				std::vector<int>{ KEY_DOWN }
			}
		};
	}

	bool Input::WasPressed(InputAction action)
	{
		for (const auto& it : INPUT_MAP)
		{
			if (it.first != action)
			{
				continue;
			}

			for (const auto& key : it.second)
			{
				if (IsKeyPressed(key))
				{
					return true;
				}
			}
		}

		return false;
	}

	bool Input::IsDown(InputAction action)
	{
		for (const auto& it : INPUT_MAP)
		{
			if (it.first != action)
			{
				continue;
			}

			for (const auto& key : it.second)
			{
				if (IsKeyDown(key))
				{
					return true;
				}
			}
		}

		return false;
	}

	bool Input::WasReleased(InputAction action)
	{
		for (const auto& it : INPUT_MAP)
		{
			if (it.first != action)
			{
				continue;
			}

			for (const auto& key : it.second)
			{
				if (IsKeyReleased(key))
				{
					return true;
				}
			}
		}

		return false;
	}
}