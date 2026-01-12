#include "Mesh.h"

#include <Backends/OpenGL/GLVertexBuffer.h>
#include <Backends/OpenGL/GLIndexBuffer.h>

namespace Sandbox::Scene
{
	Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices, const std::shared_ptr<Core::Texture>& diffuseTexture, const std::shared_ptr<Core::Texture>& aoTexture, const std::shared_ptr<Core::Texture>& emissiveTexture, const std::shared_ptr<Core::Texture>& metalnessTexture, const std::shared_ptr<Core::Texture>& normalTexture)
		: m_diffuseTexture(diffuseTexture)
		, m_aoTexture(aoTexture)
		, m_emissiveTexture(emissiveTexture)
		, m_metalnessTexture(metalnessTexture)
		, m_normalTexture(normalTexture)
		, Transform()
	{
		initialize(vertices, indices);
	}

	void Mesh::initialize(std::vector<Vertex> vertices, std::vector<uint32_t> indices)
	{
		m_vertexBuffer = std::make_shared<Backends::OpenGL::GLVertexBuffer>();
		m_vertexBuffer->create();
		m_vertexBuffer->bind();
		m_vertexBuffer->allocate(vertices.data(), vertices.size() * sizeof(Vertex));

		Graphics::Buffer::VertexBufferLayout layout;
		layout.addElement({ Graphics::Buffer::ShaderDataType::Float3, "a_position" });
		layout.addElement({ Graphics::Buffer::ShaderDataType::Float3, "a_normal" });
		layout.addElement({ Graphics::Buffer::ShaderDataType::Float2, "a_texCoord" });
		layout.addElement({ Graphics::Buffer::ShaderDataType::Float3, "a_tangent" });
		m_vertexBuffer->setLayout(layout);
		m_vertexBuffer->configureAttributes();

		m_vertexBuffer->release();

		m_indexBuffer = std::make_shared<Backends::OpenGL::GLIndexBuffer>();
		m_indexBuffer->create();
		m_indexBuffer->bind();
		m_indexBuffer->setCount(indices.size());
		m_indexBuffer->allocate(indices.data(), indices.size() * sizeof(uint32_t));
		m_indexBuffer->release();
	}
}
