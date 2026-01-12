#pragma once

#include "Graphics/RendererAPI.h"

namespace Sandbox::Backends::OpenGL
{
    class GLRendererAPI : public Graphics::RendererAPI 
    {
    public:
        void init() override;
        void clearColor(const glm::vec4& color) override;
        void clear() override;
        void drawIndexed(uint32_t indexCount = 0) override;
    };
}
