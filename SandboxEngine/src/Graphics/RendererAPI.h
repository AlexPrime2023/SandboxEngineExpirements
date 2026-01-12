#pragma once

#include "Buffers/Buffer.h"

namespace Sandbox::Graphics
{
	class RendererAPI
	{
	public:
		virtual ~RendererAPI() = default;

		virtual void init() = 0;
		virtual void clearColor(const glm::vec4& color) = 0;
		virtual void clear() = 0;
		virtual void drawIndexed(uint32_t indexCount = 0) = 0;

		static std::shared_ptr<RendererAPI> create();
	};
}