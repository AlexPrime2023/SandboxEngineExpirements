#pragma once

#include <Graphics/Buffers/VertexBuffer.h>
#include <Graphics/Buffers/IndexBuffer.h>

// TODO To Graphics
#include <Core/CubemapTexture.h>

namespace Sandbox::Scene
{
    class SkyBox
    {
    public:
        SkyBox(const std::shared_ptr<Core::CubemapTexture>& texture);
        ~SkyBox() = default;

        void initialize();

        void bind() const;
        void release() const;

        std::shared_ptr<Core::CubemapTexture> m_texture;

    private:
        std::shared_ptr<Graphics::Buffer::VertexBuffer> m_vertexBuffer;
    };
}