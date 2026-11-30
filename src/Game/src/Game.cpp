#include "game/Game.hpp"

#include "game/player/Player.hpp"
#include "game/ball/Ball.hpp"

#include "rendering/window/Window.hpp"
#include "rendering/Renderer.hpp"

namespace pong
{
	namespace
	{
		float constexpr PLAYER_WIDTH = 30.0F;
		float constexpr PLAYER_HEIGHT = 200.0F;
		float constexpr BALL_RADIUS = 15.0F;
	}

	void Game::Run()
	{
		// Setup window
		window::WindowConfig config{
			.title = "Pong",
			.width = 1280,
			.height = 720,
			.useTargetFps = true
		};

		window::Window window(config);

		window.Initialize();

		// Setup renderer
		rendering::Renderer renderer = {};

		const float logicalWidth =
			static_cast<float>(window.LogicalWidth());

		const float logicalHeight =
			static_cast<float>(window.LogicalHeight());

		renderer.Initialize(
			logicalWidth,
			logicalHeight
		);

		// Setup players
		const float halfLogicalWidth = logicalWidth * 0.5F;
		const float halfLogicalHeight = logicalHeight * 0.5F;

		const float halfHeight = 
			static_cast<float>(window.ScreenHeight()) * 0.5F;

		const float playerOneStartX = 30.0F;
		const float playerTwoStartX =
			logicalWidth - PLAYER_WIDTH - 30.0F;

		const float playerStartY =
			halfHeight + (PLAYER_HEIGHT * 0.5F);

		player::Player playerOne(
			playerOneStartX,
			playerStartY,
			true,
			PLAYER_WIDTH,
			PLAYER_HEIGHT
		);

		player::Player playerTwo(
			playerTwoStartX,
			playerStartY,
			false,
			PLAYER_WIDTH,
			PLAYER_HEIGHT
		);

		// Setup Ball
		const float ballStartX = halfLogicalWidth;
		const float ballStartY = halfLogicalHeight;
		
		ball::Ball ball(
			ballStartX,
			ballStartY,
			BALL_RADIUS
		);

		// Run loop
		while (!window.ShouldClose())
		{
			// Update players and ball
			const float deltaTime =
				static_cast<float>(window.DeltaTime());

			playerOne.Update(deltaTime, logicalHeight);
			playerTwo.Update(deltaTime, logicalHeight);
			
			ball::UpdateResult ballUpdate =
				ball.Update(
					deltaTime,
					logicalWidth,
					logicalHeight,
					playerOne,
					playerTwo
				);

			// Render players and ball
			renderer.BeginTextureMode();

			renderer.DrawPlayer(
				playerOne.PositionX(),
				playerOne.PositionY(),
				playerOne.Width(),
				playerOne.Height()
			);

			renderer.DrawPlayer(
				playerTwo.PositionX(),
				playerTwo.PositionY(),
				playerTwo.Width(),
				playerTwo.Height()
			);

			renderer.DrawBall(
				ball.PositionX(),
				ball.PositionY(),
				ball.Radius()
			);

			renderer.EndTextureMode();

			renderer.BeginDraw();
			
			renderer.DrawScore(
				playerOne.Score(),
				playerTwo.Score()
			);

			renderer.EndDraw();

			// Wait to act on ball update till after rendering
			if (ballUpdate == ball::UpdateResult::None)
			{
				continue;
			}

			ball.SetPosition(ballStartX, ballStartY);
			ball.RandomizeDirection();

			playerOne.SetPosition(playerOneStartX, playerStartY);
			playerTwo.SetPosition(playerTwoStartX, playerStartY);

			if (ballUpdate == ball::UpdateResult::Player1Score)
			{
				playerOne.IncrementScore();
				continue;
			}

			playerTwo.IncrementScore();
		}

		// Window closed
	}
}