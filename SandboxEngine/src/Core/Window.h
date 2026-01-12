#pragma once

#include "EventSystem/Event.h"

namespace Sandbox::Core
{
	class Window
	{
	public:
		struct WindowData
		{
			WindowData(const std::string& windowName, const int windowWidth, const int windowHeight) :
				name(windowName),
				width(windowWidth),
				height(windowHeight)
			{}

			std::string name;

			int width;
			int height;
		};

		using EventCallbackFn = std::function<void(Event::Event&)>;

		virtual ~Window() = default;

		virtual void update() = 0;

		virtual int width() = 0;
		virtual int height() = 0;

		virtual void setEvenCallback(const EventCallbackFn& eventCallbackFn) = 0;
		virtual void setVSync(const bool isEnabled) = 0;
		virtual bool isVSync() const = 0;

		virtual void* nativeWindow() const = 0;
	};
}