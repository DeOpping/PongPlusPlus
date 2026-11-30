#include "game/player/Player.hpp"

#include "input/Input.hpp"

using namespace pong::input;

namespace pong::player
{
	namespace
	{
		int constexpr MOVE_SPEED = 500.0F;
	}

	Player::Player(
		float posX,
		float posY,
		bool playerOne,
		float width,
		float height
	) :
		posX_(posX),
		posY_(posY),
		playerOne_(playerOne),
		width_(width),
		height_(height)
	{}

	void Player::Update(
		float deltaTime,
		float screenHeight
	)
	{
		InputAction moveUp = playerOne_
			? InputAction::P1_MOVE_UP
			: InputAction::P2_MOVE_UP;

		InputAction moveDown = playerOne_
			? InputAction::P1_MOVE_DOWN
			: InputAction::P2_MOVE_DOWN;

		if (Input::IsDown(moveUp))
		{
			posY_ -= MOVE_SPEED * deltaTime;
		}
		else if (Input::IsDown(moveDown))
		{
			posY_ += MOVE_SPEED * deltaTime;
		}

		if (posY_ > screenHeight - height_)
		{
			posY_ = screenHeight - height_;
		}

		else if (posY_ <= 0.0F)
		{
			posY_ = 0.0F;
		}
	}

	void Player::SetPosition(float x, float y)
	{
		posX_ = x;
		posY_ = y;
	}

	void Player::IncrementScore()
	{
		score_++;
	}

	float Player::PositionX() const
	{
		return posX_;
	}

	float Player::PositionY() const
	{
		return posY_;
	}

	float Player::Width() const
	{
		return width_;
	}

	float Player::Height() const
	{
		return height_;
	}

	int Player::Score() const
	{
		return score_;
	}
}