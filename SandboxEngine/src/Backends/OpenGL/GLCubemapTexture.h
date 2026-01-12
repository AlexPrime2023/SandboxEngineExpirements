#pragma once
#include "Core/CubemapTexture.h"

namespace Sandbox::Backends::OpenGL
{
	class GLCubemapTexture : public Core::CubemapTexture
	{
	public:
		~GLCubemapTexture();

		void create(int faceSize, uint32_t format, uint32_t type) override;

		void bind(uint32_t slot) const override;
		void release() const override;

		unsigned int id() const override;

	private:
		unsigned int m_cubemapId;

		int m_faceSize;
	};
}