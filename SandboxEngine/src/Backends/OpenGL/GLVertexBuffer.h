#pragma once
#include "Graphics/Buffers/VertexBuffer.h"

namespace Sandbox::Backends::OpenGL
{
	class GLVertexBuffer : public Graphics::Buffer::VertexBuffer
	{
	public:
		virtual ~GLVertexBuffer();

		void configureAttributes() override;
		void disableAttributes() override;

		bool isCreated() override;

		void destroy() override;

		void create() override;

		void bind() override;
		void release() override;

		void allocate(void* data, uint32_t size) override;

	private:
		unsigned int m_VAO;
		unsigned int m_VBO;

		bool m_isCreated = false;
		bool m_isAlreadyDestroyed = false;
	};
}
