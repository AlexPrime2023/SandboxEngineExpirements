#pragma once
#include "Core/Texture.h"

namespace Sandbox::Backends::OpenGL
{
	class GLTexture : public Core::Texture
	{
	public:
		GLTexture(const std::string& path);
		~GLTexture();

		void bind(unsigned int slot = 0) const override;
		void release() const override;

		unsigned int id() const override;

	private:
		unsigned int m_textureID;
	};
}