#pragma once

namespace pong::player
{
	class Player;
}

namespace pong::ball
{
	enum class UpdateResult
	{
		None,
		Player1Score,
		Player2Score
	};

	class Ball final
	{
	private:
		float posX_{};
		float posY_{};
		float radius_{};

		int directionX_{ 0 };
		int directionY_{ 0 };

	public:
		Ball(float posX, float posY, float radius);

		UpdateResult Update(
			float deltaTime,
			float screenWidth,
			float screenHeight,
			const player::Player& playerOne,
			const player::Player & playerTwo
		);

		void SetPosition(float x, float y);
		void RandomizeDirection();

		float PositionX() const;
		float PositionY() const;

		float Radius() const;
	};
}