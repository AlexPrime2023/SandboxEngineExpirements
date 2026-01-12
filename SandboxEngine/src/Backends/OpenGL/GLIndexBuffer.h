#pragma once
#include "Graphics/Buffers/IndexBuffer.h"

namespace Sandbox::Backends::OpenGL
{
	class GLIndexBuffer : public Graphics::Buffer::IndexBuffer
	{
	public:
		virtual ~GLIndexBuffer();

		bool isCreated() override;

		void destroy() override;

		void create() override;

		void bind() override;
		void release() override;

		void allocate(void* data, uint32_t size) override;

	private:
		unsigned int m_indexBufferId;

		bool m_isCreated = false;
		bool m_isAlreadyDestroyed = false;
	};
}
