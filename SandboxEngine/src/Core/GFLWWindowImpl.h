#pragma once
#include "Core/Window.h"

class GLFWwindow;

namespace Sandbox::Core
{
	class GLFWWindowImpl : public Window
	{
	public:
		GLFWWindowImpl() = delete;
		GLFWWindowImpl(const WindowData& windowData);
		virtual ~GLFWWindowImpl();

		void update() override;

		int width() override;
		int height() override;

		void setEvenCallback(const EventCallbackFn& eventCallbackFn) override;
		void setVSync(const bool isEnabled) override;
		bool isVSync() const override;

		void* nativeWindow() const override { return m_window; }

	private:
		GLFWwindow* m_window = nullptr;
		bool m_isVSyncEnabled = false;

		struct WindowEvent
		{
			int width = 0;
			int height = 0;

			EventCallbackFn eventCallbackFn;
		} m_eventCallback;

		void shutDown();
	};
}
