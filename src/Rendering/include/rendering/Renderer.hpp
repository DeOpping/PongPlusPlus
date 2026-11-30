#pragma once

namespace pong::rendering
{
	class Renderer final
	{
	public:
		Renderer() = default;
		~Renderer();

		void Initialize(int logicalWidth, int logicalHeight);

		void BeginTextureMode();

		void DrawPlayer(
			float posX,
			float posY,
			float width,
			float height
		);

		void DrawBall(
			float posX,
			float posY,
			float radius
		);

		void EndTextureMode();

		void BeginDraw();
		void DrawScore(int scoreOne, int scoreTwo);
		void EndDraw();

	private:
		float Scale() const;

		void Shutdown();

	};
}