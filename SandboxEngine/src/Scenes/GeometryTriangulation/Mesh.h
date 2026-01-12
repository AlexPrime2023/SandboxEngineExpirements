#pragma once

#include <Graphics/Buffers/VertexBuffer.h>
#include <Graphics/Buffers/IndexBuffer.h>

#include "Scenes/Transform.h"

// TODO To Graphics
#include <Core/Texture.h>

namespace Sandbox::Scene
{
    struct Vertex {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 texCoord;
        glm::vec3 tangent;

        Vertex(const glm::vec3& pos, const glm::vec3& norm, const glm::vec2& tex, glm::vec3 tan)
            : position(pos)
            , normal(norm)
            , texCoord(tex) 
            , tangent(tan)
        {}
    };

	class Mesh : public Transform
	{
    public:
        Mesh(const std::vector<Vertex>& vertices, const std::vector<uint32_t>& indices,
            const std::shared_ptr<Core::Texture>& diffuseTexture, const std::shared_ptr<Core::Texture>& aoTexture,
            const std::shared_ptr<Core::Texture>& emissiveTexture, const std::shared_ptr<Core::Texture>& metalnessTexture,
            const std::shared_ptr<Core::Texture>& normalTexture);
        ~Mesh() = default;

        inline const std::shared_ptr<Graphics::Buffer::VertexBuffer>& vertexBuffer() const { return m_vertexBuffer; };
        inline const std::shared_ptr<Graphics::Buffer::IndexBuffer>& indexBuffer() const { return m_indexBuffer; };

        inline const std::shared_ptr<Core::Texture> diffuse() const { return m_diffuseTexture; }
        inline const std::shared_ptr<Core::Texture> ao() const { return m_aoTexture; }
        inline const std::shared_ptr<Core::Texture> emissive() const { return m_emissiveTexture; }
        inline const std::shared_ptr<Core::Texture> metalness() const { return m_metalnessTexture; }
        inline const std::shared_ptr<Core::Texture> normal() const { return m_normalTexture; }

    private:
        void initialize(std::vector<Vertex> vertices, std::vector<uint32_t> indices);

    private:
        std::shared_ptr<Graphics::Buffer::VertexBuffer> m_vertexBuffer;
        std::shared_ptr<Graphics::Buffer::IndexBuffer> m_indexBuffer;

        std::shared_ptr<Core::Texture> m_diffuseTexture;
        std::shared_ptr<Core::Texture> m_aoTexture;
        std::shared_ptr<Core::Texture> m_emissiveTexture;
        std::shared_ptr<Core::Texture> m_metalnessTexture;
        std::shared_ptr<Core::Texture> m_normalTexture;
	};
}