#include "rendering/window/Window.hpp"

#include <raylib.h>

namespace pong::window
{
	Window::Window(WindowConfig config) :
		config_(config)
	{}

	Window::~Window()
	{
		Shutdown();
	}

	void Window::Initialize()
	{
		if (initialized_)
		{
			return;
		}

		unsigned int flags = 0;

		if (config_.resizable)
		{
			flags |= FLAG_WINDOW_RESIZABLE;
		}

		if (config_.vsync)
		{
			flags |= FLAG_VSYNC_HINT;
		}

		if (config_.borderless)
		{
			flags |= FLAG_BORDERLESS_WINDOWED_MODE;
		}

		SetConfigFlags(flags);

		InitWindow(
			config_.width,
			config_.height,
			config_.title
		);

		SetWindowMinSize(config_.minWidth, config_.minHeight);

		if (config_.useTargetFps)
		{
			int targetFPS = config_.targetFPS;

			if (targetFPS < 1)
			{
				targetFPS = 1;
			}

			SetTargetFPS(targetFPS);
		}

		initialized_ = true;
	}

	int Window::Width() const
	{
		return config_.width;
	}

	int Window::Height() const
	{
		return config_.height;
	}

	int Window::ScreenWidth() const
	{
		return GetScreenWidth();
	}

	int Window::ScreenHeight() const
	{
		return GetScreenHeight();
	}

	int Window::LogicalWidth() const
	{
		return config_.logicalWidth;
	}

	int Window::LogicalHeight() const
	{
		return config_.logicalHeight;
	}

	double Window::Time() const
	{
		return GetTime();
	}

	double Window::DeltaTime() const
	{
		return GetFrameTime();
	}

	bool Window::Initialized() const
	{
		return initialized_;
	}

	bool Window::ShouldClose() const
	{
		return WindowShouldClose();
	}

	void Window::Shutdown()
	{
		if (!initialized_)
		{
			return;
		}

		CloseWindow();

		initialized_ = false;
	}
}