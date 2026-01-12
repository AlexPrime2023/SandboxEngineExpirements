#include "GFLWWindowImpl.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <Utils/Logger/Log.h>

#include "EventSystem/WindowEvent.h"
#include "EventSystem/MouseEvent.h"
#include "EventSystem/KeyEvent.h"

namespace Sandbox::Core
{
	GLFWWindowImpl::GLFWWindowImpl(const WindowData& windowData)
	{
		glfwInit();
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		m_eventCallback.width = windowData.width;
		m_eventCallback.height = windowData.height;

		m_window = glfwCreateWindow(windowData.width, windowData.height, windowData.name.c_str(), NULL, NULL);
		if (!m_window) {
			LOG_ERROR("Failed to create GLFW window");

			glfwTerminate();
			return;
		}

		LOG_INFO("Create GLFW window");
		LOG_INFO("OpenGL version: {0}", glfwGetVersionString());

		glfwSetWindowUserPointer(m_window, &m_eventCallback);

		glfwMakeContextCurrent(m_window); // move to render
		setVSync(true);

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
			LOG_ERROR("Failed to initialize GLAD");

		glfwSetWindowCloseCallback(m_window, [](GLFWwindow* window)
			{
				WindowEvent& eventCallback = *(WindowEvent*)glfwGetWindowUserPointer(window); // rename

				Event::WindowCloseEvent event;
				eventCallback.eventCallbackFn(event);
			});

		glfwSetWindowSizeCallback(m_window, [](GLFWwindow* window, int width, int height)
			{
				WindowEvent& eventCallback = *(WindowEvent*)glfwGetWindowUserPointer(window); // rename

				eventCallback.width = width;
				eventCallback.height = height;

				Event::WindowResizeEvent event(width, height);
				eventCallback.eventCallbackFn(event);
			});

		glfwSetCursorPosCallback(m_window, [](GLFWwindow* window, double xPos, double yPos)
			{
				WindowEvent& eventCallback = *(WindowEvent*)glfwGetWindowUserPointer(window); // rename

				Event::MouseMovedEvent event(xPos, yPos);
				eventCallback.eventCallbackFn(event);
			});

		glfwSetScrollCallback(m_window, [](GLFWwindow* window, double xOffset, double yOffset)
			{
				WindowEvent& eventCallback = *(WindowEvent*)glfwGetWindowUserPointer(window); // rename

				Event::MouseScrolledEvent event((float)xOffset, (float)yOffset);
				eventCallback.eventCallbackFn(event);
			});

		glfwSetMouseButtonCallback(m_window, [](GLFWwindow* window, int button, int action, int mods)
			{
				std::cout << mods << std::endl;

				WindowEvent& eventCallback = *(WindowEvent*)glfwGetWindowUserPointer(window); // rename

				switch (action)
				{
				case GLFW_PRESS:
				{
					Event::MouseButtonPressedEvent event(button);
					eventCallback.eventCallbackFn(event);
					break;
				}
				case GLFW_RELEASE:
				{
					Event::MouseButtonReleasedEvent event(button);
					eventCallback.eventCallbackFn(event);
					break;
				}
				}
			});

		glfwSetKeyCallback(m_window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
			{
				WindowEvent& eventCallback = *(WindowEvent*)glfwGetWindowUserPointer(window); // rename

				switch (action)
				{
				case GLFW_PRESS:
				{
					Event::KeyPressedEvent event(key, 0);
					eventCallback.eventCallbackFn(event);
					break;
				}
				case GLFW_RELEASE:
				{
					Event::KeyReleasedEvent event(key);
					eventCallback.eventCallbackFn(event);
					break;
				}
				case GLFW_REPEAT:
				{
					Event::KeyPressedEvent event(key, true);
					eventCallback.eventCallbackFn(event);
					break;
				}
				}
			});

		glfwSetCharCallback(m_window, [](GLFWwindow* window, unsigned int keycode)
			{
				WindowEvent& eventCallback = *(WindowEvent*)glfwGetWindowUserPointer(window); // rename

				Event::KeyTypedEvent event(keycode);
				eventCallback.eventCallbackFn(event);
			});
	}

	GLFWWindowImpl::~GLFWWindowImpl()
	{
		shutDown();
	}

	void GLFWWindowImpl::update()
	{
		glfwSwapBuffers(m_window);
		glfwPollEvents();
	}

	int GLFWWindowImpl::width()
	{
		return m_eventCallback.width;
	}

	int GLFWWindowImpl::height()
	{
		return m_eventCallback.height;
	}

	void GLFWWindowImpl::setEvenCallback(const EventCallbackFn& eventCallbackFn)
	{
		m_eventCallback.eventCallbackFn = eventCallbackFn;
	}

	void GLFWWindowImpl::setVSync(const bool isEnabled)
	{
		m_isVSyncEnabled = isEnabled;

		if (m_isVSyncEnabled)
			glfwSwapInterval(1);
		else
			glfwSwapInterval(0);
	}

	bool GLFWWindowImpl::isVSync() const
	{
		return m_isVSyncEnabled;
	}

	void GLFWWindowImpl::shutDown()
	{
		LOG_INFO("Shutdown GLFW window");

		glfwDestroyWindow(m_window);
		glfwTerminate();
	}
}
