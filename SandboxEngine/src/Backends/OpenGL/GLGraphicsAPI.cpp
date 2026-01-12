#include "GLGraphicsAPI.h"

namespace Sandbox::Backends::OpenGL
{
	void GLGraphicsAPI::makeContextCurrent(void* nativeWindow)
	{
		glfwMakeContextCurrent(static_cast<GLFWwindow*>(nativeWindow));
	}
}
