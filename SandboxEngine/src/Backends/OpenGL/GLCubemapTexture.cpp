#include "GLCubemapTexture.h"

#include "Utils/Logger/Log.h"

namespace Sandbox::Backends::OpenGL
{
	GLCubemapTexture::~GLCubemapTexture()
	{
		glDeleteTextures(1, &m_cubemapId);
	}

	void GLCubemapTexture::create(int faceSize, uint32_t format, uint32_t type)
	{
		m_faceSize = faceSize;

		glGenTextures(1, &m_cubemapId);
		glBindTexture(GL_TEXTURE_CUBE_MAP, m_cubemapId);

		for (GLuint face = 0; face < 6; ++face)
		{
			glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, GL_RGBA32F, faceSize, faceSize, 0, format, type, nullptr);
		}

		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

		//glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

		LOG_INFO("OpenGL Cubemap created with size: " + std::to_string(faceSize) + "x" + std::to_string(faceSize));
	}

	void GLCubemapTexture::bind(uint32_t slot) const
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_CUBE_MAP, m_cubemapId);
	}

	void GLCubemapTexture::release() const
	{
		glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	}

	unsigned int GLCubemapTexture::id() const
	{
		return m_cubemapId;
	}
}
