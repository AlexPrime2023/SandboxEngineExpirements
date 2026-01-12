#pragma once

#include "Buffer.h"
#include "VertexBufferLayout.h"

namespace Sandbox::Graphics::Buffer
{
	class VertexBuffer : public Buffer
	{
	public:
		inline void setLayout(const VertexBufferLayout& layout) { m_layout = layout; };
		inline const VertexBufferLayout& layout() const { return m_layout; };

		virtual void configureAttributes() = 0;
		virtual void disableAttributes() = 0;

	protected:
		VertexBufferLayout m_layout;
	};
}