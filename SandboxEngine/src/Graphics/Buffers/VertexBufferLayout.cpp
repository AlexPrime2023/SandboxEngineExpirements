#include "VertexBufferLayout.h"

namespace Sandbox::Graphics::Buffer
{
	BufferElement::BufferElement(ShaderDataType type, const std::string& name, bool normalized)
		: name(name)
		, type(type)
		, size(sizeByType(type))
		, offset(0)
		, normalized(normalized)
	{}

	uint32_t BufferElement::componentCount() const
	{
		switch (type) 
		{
		case ShaderDataType::Float:
			return 1;
		case ShaderDataType::Float2:
			return 2;
		case ShaderDataType::Float3:
			return 3;
		case ShaderDataType::Float4:
			return 4;
		case ShaderDataType::Mat3:
			return 3 * 3;
		case ShaderDataType::Mat4:
			return 4 * 4;
		case ShaderDataType::Int:
			return 1;
		case ShaderDataType::Int2:
			return 2;
		case ShaderDataType::Int3:
			return 3;
		case ShaderDataType::Int4:
			return 4;
		case ShaderDataType::Bool:
			return 1;
		default:
			return 0;
		}
	}

	uint32_t BufferElement::sizeByType(ShaderDataType type)
	{
		switch (type) 
		{
		case ShaderDataType::Float: 
			return 4;
		case ShaderDataType::Float2: 
			return 4 * 2;
		case ShaderDataType::Float3: 
			return 4 * 3;
		case ShaderDataType::Float4: 
			return 4 * 4;
		case ShaderDataType::Mat3: 
			return 4 * 3 * 3;
		case ShaderDataType::Mat4: 
			return 4 * 4 * 4;
		case ShaderDataType::Int:
			return 4;
		case ShaderDataType::Int2: 
			return 4 * 2;
		case ShaderDataType::Int3: 
			return 4 * 3;
		case ShaderDataType::Int4: 
			return 4 * 4;
		case ShaderDataType::Bool: 
			return 1;
		default: 
			return 1;
		}
	}

	VertexBufferLayout::VertexBufferLayout()
		: m_stride(0)
	{}

	void VertexBufferLayout::addElement(const BufferElement& element)
	{
		m_elements.push_back(element);
		m_elements.back().offset = m_stride;
		m_stride += element.size;
	}
}
