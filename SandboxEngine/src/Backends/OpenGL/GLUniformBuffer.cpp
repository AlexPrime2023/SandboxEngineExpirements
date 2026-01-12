#include "GLUniformBuffer.h"

namespace Sandbox::Backends::OpenGL
{
	GLUniformBuffer::~GLUniformBuffer()
	{
		if (!m_isAlreadyDestroyed)
			destroy();
	}

	bool GLUniformBuffer::isCreated()
	{
		return m_isCreated;
	}

	void GLUniformBuffer::destroy()
	{
		glDeleteBuffers(1, &m_UBO);

		// TODO VAO, VBO and EBO = 0
		m_UBO = 0;

		m_isAlreadyDestroyed = true;
		m_isCreated = false;
	}

	void GLUniformBuffer::create(uint32_t size, uint32_t bindingPoint)
	{
		glGenBuffers(1, &m_UBO);
		glBindBuffer(GL_UNIFORM_BUFFER, m_UBO);
		glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
		glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, m_UBO);

		m_bindingPoint = bindingPoint;

		m_isAlreadyDestroyed = false;
		m_isCreated = true;
	}

	void GLUniformBuffer::bind()
	{
		glBindBuffer(GL_UNIFORM_BUFFER, m_UBO);
	}

	void GLUniformBuffer::release()
	{
		glBindBuffer(GL_UNIFORM_BUFFER, 0);
	}

	void GLUniformBuffer::allocate(void* data, uint32_t size)
	{
		glBindBuffer(GL_UNIFORM_BUFFER, m_UBO);
		glBufferData(GL_UNIFORM_BUFFER, size, data, GL_DYNAMIC_DRAW);
	}

	void GLUniformBuffer::update(void* data, uint32_t size, uint32_t offset)
	{
		glBindBuffer(GL_UNIFORM_BUFFER, m_UBO);
		glBufferSubData(GL_UNIFORM_BUFFER, offset, size, data);
	}
}
