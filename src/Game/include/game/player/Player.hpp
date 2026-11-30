#pragma once

namespace pong::player
{
	class Player final
	{
	private:
		float posX_{};
		float posY_{};
		float width_{};
		float height_{};

		bool playerOne_{ true };

		int score_{ 0 };

	public:
		Player(
			float posX,
			float posY,
			bool playerOne,
			float width = 50.0F,
			float height = 200.0F
		);

		~Player() = default;

		Player(const Player&) = delete;
		Player operator=(const Player&) = delete;

		Player(Player&&) = delete;
		Player operator=(Player&&) = delete;

		void Update(
			float deltaTime,
			float screenHeight
		);

		void SetPosition(float x, float y);

		void IncrementScore();

		float PositionX() const;
		float PositionY() const;

		float Width() const;
		float Height() const;

		int Score() const;
	};
}