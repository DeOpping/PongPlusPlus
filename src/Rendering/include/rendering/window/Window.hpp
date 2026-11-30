#pragma once

namespace pong::window
{
	struct WindowConfig final
	{
		const char* title;
		int width;
		int height;
		int minWidth = 480;
		int minHeight = 360;
		int logicalWidth = 1920;
		int logicalHeight = 1080;
		bool resizable = true;
		bool vsync = false;
		bool borderless = false;
		bool useTargetFps = false;
		int targetFPS = 60;
	};

	class Window final
	{
	private:
		WindowConfig config_;

		bool initialized_{};

	public:
		explicit Window(WindowConfig config = {});
		~Window();

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;

		Window(Window&&) = delete;
		Window& operator=(Window&&) = delete;

		void Initialize();

		int Width() const;
		int Height() const;

		int ScreenWidth() const;
		int ScreenHeight() const;

		int LogicalWidth() const;
		int LogicalHeight() const;

		double Time() const;
		double DeltaTime() const;

		bool Initialized() const;
		bool ShouldClose() const;

	private:
		void Shutdown();
	};
}