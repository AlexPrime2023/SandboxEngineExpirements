#pragma once

#include "Core/GraphicsAPI.h"

namespace Sandbox::Backends::OpenGL 
{
    class GLGraphicsAPI : public Graphics::GraphicsAPI 
    {
    public:
        void makeContextCurrent(void* nativeWindow) override;
    };
}