#pragma once
#include "Core/Texture.h"

namespace Sandbox::Backends::OpenGL
{
	class GLHDRTexture : public Core::Texture
	{
	public:
		GLHDRTexture(const std::string& path);
		~GLHDRTexture();

		void bind(unsigned int slot = 0) const override;
		void release() const override;

		unsigned int id() const override;

	private:
		unsigned int m_textureID;
	};
}