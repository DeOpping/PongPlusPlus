#include "game/ball/Ball.hpp"

#include "game/player/Player.hpp"

#include <random>

namespace pong::ball
{
	namespace
	{
		float constexpr BALL_SPEED = 200.0F;

		std::mt19937 rng(std::random_device{}());
		std::bernoulli_distribution coinToss;
	}

	Ball::Ball(
		float posX,
		float posY,
		float radius
	) :
		posX_(posX),
		posY_(posY),
		radius_(radius)
	{
		RandomizeDirection();
	}

	UpdateResult Ball::Update(
		float deltaTime,
		float screenWidth,
		float screenHeight,
		const player::Player& playerOne,
		const player::Player& playerTwo
	)
	{
		posX_ += (BALL_SPEED * deltaTime) * directionX_;
		posY_ += (BALL_SPEED * deltaTime) * directionY_;

		// Hit screen top/bottom boundaries
		if (posY_ <= radius_ || posY_ >= screenHeight - radius_)
		{
			directionY_ *= -1;
		}

		// Hit screen left boundary
		if (posX_ <= radius_)
		{
			return UpdateResult::Player2Score;
		}

		// Hit screen right boundary
		else if (posX_ >= screenWidth - radius_)
		{
			return UpdateResult::Player1Score;
		}

		const float ballLeftEdge = posX_ - radius_;
		const float ballRightEdge = posX_ + radius_;
		const float ballTopEdge = posY_ + radius_;
		const float ballBottomEdge = posY_ - radius_;

		// Hit player1
		if (directionX_ < 0.0F)
		{
			const float leftEdge = playerOne.PositionX();

			const float rightEdge =
				leftEdge + playerOne.Width();

			// Hit the left or right edge
			if (ballRightEdge >= leftEdge &&
				ballLeftEdge <= rightEdge)
			{
				const float topEdge = playerOne.PositionY();
				const float bottomEdge = topEdge + playerOne.Height();

				// Was in the y range to hit the paddle
				if (ballTopEdge >= topEdge &&
					ballBottomEdge <= bottomEdge)
				{
					directionX_ *= -1;
					return UpdateResult::None;
				}
			}
		}

		// Hit player2
		if (directionX_ > 0.0F)
		{
			// Hit the left or right edge
			const float leftEdge = playerTwo.PositionX();

			const float rightEdge =
				leftEdge + playerTwo.Width();

			if (ballRightEdge >= leftEdge &&
				ballLeftEdge <= rightEdge)
			{
				const float topEdge = playerTwo.PositionY();
				const float bottomEdge = topEdge + playerTwo.Height();

				// Was in the y range to hit the paddle
				if (ballTopEdge >= topEdge &&
					ballBottomEdge <= bottomEdge)
				{
					directionX_ *= -1;
				}
			}
		}

		return UpdateResult::None;
	}

	void Ball::SetPosition(float x, float y)
	{
		posX_ = x;
		posY_ = y;
	}

	void Ball::RandomizeDirection()
	{
		bool rightX = coinToss(rng);
		bool upY = coinToss(rng);

		directionX_ = rightX ? 1 : -1;
		directionY_ = upY ? -1 : 1;
	}

	float Ball::PositionX() const
	{
		return posX_;
	}

	float Ball::PositionY() const
	{
		return posY_;
	}

	float Ball::Radius() const
	{
		return radius_;
	}
}