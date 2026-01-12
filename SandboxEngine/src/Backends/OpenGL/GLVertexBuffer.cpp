#include "GLVertexBuffer.h"

namespace Sandbox::Backends::OpenGL
{
	GLVertexBuffer::~GLVertexBuffer()
	{
		if (!m_isAlreadyDestroyed)
			destroy();
	}

	void GLVertexBuffer::configureAttributes()
	{
		const auto& elements = m_layout.elements();

		uint32_t index = 0;
		for (const auto& element : elements)
		{
			glEnableVertexAttribArray(index);
			glVertexAttribPointer(index, element.componentCount(), GL_FLOAT, element.normalized ? GL_TRUE : GL_FALSE, m_layout.stride(), (void*)element.offset);
			index++;
		}
	}

	void GLVertexBuffer::disableAttributes()
	{
		const auto& elements = m_layout.elements();

		uint32_t index = 0;
		for (const auto& element : elements)
		{
			glDisableVertexAttribArray(index);
			index++;
		}
	}

	bool GLVertexBuffer::isCreated()
	{
		return m_isCreated;
	}

	void GLVertexBuffer::destroy()
	{
		glDeleteVertexArrays(1, &m_VAO);
		glDeleteBuffers(1, &m_VBO);

		m_isAlreadyDestroyed = true;
		m_isCreated = false;
	}

	void GLVertexBuffer::create()
	{
		glGenVertexArrays(1, &m_VAO);
		glGenBuffers(1, &m_VBO);

		m_isCreated = true;
	}

	void GLVertexBuffer::bind()
	{
		glBindVertexArray(m_VAO);
		glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	}

	void GLVertexBuffer::release()
	{
		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}

	void GLVertexBuffer::allocate(void* data, uint32_t size)
	{
		glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
	}
}
