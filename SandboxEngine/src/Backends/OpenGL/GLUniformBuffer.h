#pragma once

#include "Graphics/Buffers/UniformBuffer.h"

namespace Sandbox::Backends::OpenGL
{
    class GLUniformBuffer : public Graphics::Buffer::UniformBuffer
    {
	public:
		virtual ~GLUniformBuffer();

		bool isCreated() override;

		void destroy() override;
		void create(uint32_t size, uint32_t bindingPoint) override;

		void bind() override;
		void release() override;

		void allocate(void* data, uint32_t size) override;
		void update(void* data, uint32_t size, uint32_t offset = 0) override;

	private:
		unsigned int m_UBO;
		uint32_t m_bindingPoint = 0;

		bool m_isCreated = false;
		bool m_isAlreadyDestroyed = false;
    };
}