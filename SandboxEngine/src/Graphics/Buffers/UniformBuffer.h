#pragma once

#include "Buffer.h"

namespace Sandbox::Graphics::Buffer
{
	class UniformBuffer : public Buffer
	{
	public:
		virtual void create(uint32_t size, uint32_t bindingPoint) = 0;
		virtual void update(void* data, uint32_t size, uint32_t offset = 0) = 0;

	private:
		void create() override {}
	};
}