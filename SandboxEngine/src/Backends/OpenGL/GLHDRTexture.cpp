#include "GLHDRTexture.h"
#include "Utils/Logger/Log.h"

#include "stb_image.h"

namespace Sandbox::Backends::OpenGL
{
	GLHDRTexture::GLHDRTexture(const std::string& path)
	{
		//stbi_set_flip_vertically_on_load(true);

		int width = 0;
		int height = 0;
		int nrChannels = 0;

		float* data = stbi_loadf(path.c_str(), &width, &height, &nrChannels, 0);
		if (!data) {
			LOG_ERROR("Failed to load HDR texture: " + path);
			return;
		}

		GLenum internalFormat = GL_RGB16F;
		GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;

		glGenTextures(1, &m_textureID);
		glBindTexture(GL_TEXTURE_2D, m_textureID);
		glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, GL_FLOAT, data);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);

		LOG_INFO("Loaded HDR texture: " + path);
	}

	GLHDRTexture::~GLHDRTexture()
	{
		glDeleteTextures(1, &m_textureID);
	}

	void GLHDRTexture::bind(unsigned int slot) const
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, m_textureID);
	}

	void GLHDRTexture::release() const
	{
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	unsigned int GLHDRTexture::id() const
	{
		return m_textureID;
	}
}
