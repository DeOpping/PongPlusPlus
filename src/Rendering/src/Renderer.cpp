#include "rendering/Renderer.hpp"

#include <raylib.h>

#include <string>
#include <algorithm>

namespace pong::rendering
{
	namespace
	{
		Color constexpr PLAYER_COLOR = RAYWHITE;
		Color constexpr BALL_COLOR = RAYWHITE;
		Color constexpr BACKGROUND_COLOR = DARKGRAY;
		Color constexpr WINDOW_BACKGROUND_COLOR = BLACK;

		float constexpr SCORE_Y = 100.0F;

		RenderTexture2D target;
		float logicalWidth;
		float logicalHeight;
	}

	Renderer::~Renderer()
	{
		Shutdown();
	}

	void Renderer::Initialize(int width, int height)
	{
		logicalWidth = width;
		logicalHeight = height;

		target = LoadRenderTexture(
			logicalWidth,
			logicalHeight
		);

		SetTextureFilter(
			target.texture,
			TEXTURE_FILTER_BILINEAR
		);
	}

	void Renderer::BeginTextureMode()
	{
		::BeginTextureMode(target);
		ClearBackground(BACKGROUND_COLOR);
	}

	void Renderer::DrawPlayer(
		float posX,
		float posY,
		float width,
		float height
	)
	{
		DrawRectangle(
			posX,
			posY,
			width,
			height,
			PLAYER_COLOR
		);
	}

	void Renderer::DrawBall(
		float posX,
		float posY,
		float radius
	)
	{
		DrawCircle(
			posX,
			posY,
			radius,
			BALL_COLOR
		);
	}

	void Renderer::EndTextureMode()
	{
		::EndTextureMode();
	}

	float Renderer::Scale() const
	{
		return std::min(
			static_cast<float>(GetScreenWidth()) / logicalWidth,
			static_cast<float>(GetScreenHeight()) / logicalHeight
		);
	}

	void Renderer::BeginDraw()
	{
		BeginDrawing();

		ClearBackground(WINDOW_BACKGROUND_COLOR);

		const float scale = Scale();

		DrawTexturePro(
			target.texture,
			Rectangle{
				0.0F,
				0.0F,
				static_cast<float>(target.texture.width),
				-static_cast<float>(target.texture.height)
			},
			Rectangle{
				(GetScreenWidth() - (logicalWidth * scale)) * 0.5F,
				(GetScreenHeight() - (logicalHeight * scale)) * 0.5F,
				logicalWidth * scale,
				logicalHeight * scale
			},
			Vector2{ 0, 0 },
			0.0F,
			WHITE
		);

		DrawFPS(10, 10);
	}

	void Renderer::DrawScore(int scoreOne, int scoreTwo)
	{
		const float halfWidth =
			static_cast<float>(GetScreenWidth()) * 0.5F;

		DrawText(
			std::to_string(scoreOne).c_str(),
			halfWidth - 100.0F,
			SCORE_Y,
			48,
			BLACK
		);

		DrawText(
			std::to_string(scoreTwo).c_str(),
			halfWidth + 100.0F,
			SCORE_Y,
			48,
			BLACK
		);
	}

	void Renderer::EndDraw()
	{
		EndDrawing();
	}

	void Renderer::Shutdown()
	{}
}