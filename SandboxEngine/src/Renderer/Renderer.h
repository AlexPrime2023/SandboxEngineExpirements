#pragma once

#include "Graphics/RendererAPI.h"

#include "Graphics/Buffers/VertexBuffer.h"
#include "Graphics/Buffers/IndexBuffer.h"

namespace Sandbox::Renderer 
{
    class Renderer 
    {
    public:
        enum class RenderPass { Forward, Deferred };

    public:
        static void init(std::shared_ptr<Graphics::RendererAPI> api);
        
        static void clearColor(const glm::vec4& color);
        static void clear();

        static void beginFrame();
        static void endFrame();
        static void render(const std::shared_ptr<Graphics::Buffer::VertexBuffer>& vertexBuffer, 
                           const std::shared_ptr<Graphics::Buffer::IndexBuffer>& indexBuffer);

    private:
        static std::shared_ptr<Graphics::RendererAPI> s_RendererAPI;
    };
}