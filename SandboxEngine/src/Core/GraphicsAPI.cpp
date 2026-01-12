#include "GraphicsAPI.h"

#include "Backends/OpenGL/GLGraphicsAPI.h"

namespace Sandbox::Graphics
{
	std::shared_ptr<GraphicsAPI> Sandbox::Graphics::GraphicsAPI::create()
	{
		// TODO Add factory
		return std::make_shared<Backends::OpenGL::GLGraphicsAPI>();
	}
}
