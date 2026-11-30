#pragma once

namespace pong::input
{
	enum class InputAction
	{
		P1_MOVE_UP,
		P1_MOVE_DOWN,

		P2_MOVE_UP,
		P2_MOVE_DOWN,
	};

	class Input final
	{
	private:
		Input() = default;
		~Input() = default;

		Input(const Input&) = delete;
		Input operator=(const Input&) = delete;

		Input(Input&&) = delete;
		Input operator=(Input&&) = delete;

	public:
		static bool WasPressed(InputAction action);
		static bool IsDown(InputAction action);
		static bool WasReleased(InputAction action);

	};
}