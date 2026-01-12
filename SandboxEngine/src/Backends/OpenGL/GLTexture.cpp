#include "GLTexture.h"
#include "Utils/Logger/Log.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace Sandbox::Backends::OpenGL
{
	GLTexture::GLTexture(const std::string& path)
	{
		glGenTextures(1, &m_textureID);
		glBindTexture(GL_TEXTURE_2D, m_textureID);

		int width = 0;
		int height = 0;
		int nrChannels = 0;

		//stbi_set_flip_vertically_on_load(true);

		unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
	
		if (data) {
			GLenum format = nrChannels == 4 ? GL_RGBA : GL_RGB;
			glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);

			LOG_INFO("Created texture:" + path);
		}
		else {
			// TODO Format
			LOG_ERROR("Failed to load texture: " + path);
		}
		stbi_image_free(data);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	}

	GLTexture::~GLTexture()
	{
		glDeleteTextures(1, &m_textureID);
	}

	void GLTexture::bind(unsigned int slot) const
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, m_textureID);
	}

	void GLTexture::release() const
	{
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	unsigned int GLTexture::id() const
	{
		return m_textureID;
	}
}
