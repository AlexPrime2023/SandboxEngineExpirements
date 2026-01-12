#include "GLRendererAPI.h"

#include <Utils/Logger/Log.h>

namespace Sandbox::Backends::OpenGL
{
	void GLRendererAPI::init()
	{
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);

		glEnable(GL_MULTISAMPLE);
		glEnable(GL_LINE_SMOOTH);

		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glfwWindowHint(GLFW_SAMPLES, 4);

		LOG_INFO("OpenGL initialed");

		GLint isMultisampleEnabled;
		glGetIntegerv(GL_MULTISAMPLE, &isMultisampleEnabled);
		LOG_INFO("Multisampling enabled: " + std::to_string(isMultisampleEnabled));
	}

	void GLRendererAPI::clearColor(const glm::vec4& color)
	{
		glClearColor(color.r, color.g, color.b, color.a);
	}

	void GLRendererAPI::clear()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void GLRendererAPI::drawIndexed(uint32_t indexCount)
	{
		glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
	}
}
