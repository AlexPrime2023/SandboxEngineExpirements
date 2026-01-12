#pragma once

#include "Buffer.h"

namespace Sandbox::Graphics::Buffer
{
	class IndexBuffer : public Buffer
	{
	public:
		void setCount(int count) { m_count = count; }
		inline const int count() const { return m_count; }

	private:
		int m_count;
	};
}