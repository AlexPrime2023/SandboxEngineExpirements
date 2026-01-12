#include "RendererAPI.h"
#include "Backends/OpenGL/GLRendererAPI.h"

namespace Sandbox::Graphics
{
    std::shared_ptr<RendererAPI> RendererAPI::create()
    {
        // TODO Add factory
        return std::make_shared<Backends::OpenGL::GLRendererAPI>();
    }
}
