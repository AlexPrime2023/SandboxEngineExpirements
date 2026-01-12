#include "Renderer.h"
#include <Utils/Logger/Log.h>

namespace Sandbox::Renderer
{
	std::shared_ptr<Graphics::RendererAPI> Renderer::s_RendererAPI = nullptr;

	void Renderer::init(std::shared_ptr<Graphics::RendererAPI> api)
	{
		if (!api) {
			LOG_ERROR("RendererAPI is null!");
			return;
		}

		s_RendererAPI = api;
		s_RendererAPI->init();
		LOG_INFO("Renderer initialized");
	}

	void Renderer::clearColor(const glm::vec4& color)
	{
		s_RendererAPI->clearColor(color);
	}

	void Renderer::clear()
	{
		s_RendererAPI->clear();
	}

	void Renderer::beginFrame()
	{
		LOG_INFO("Frame started");
	}

	void Renderer::endFrame()
	{
		LOG_INFO("Frame ended");
	}

	void Renderer::render(const std::shared_ptr<Graphics::Buffer::VertexBuffer>& vertexBuffer, const std::shared_ptr<Graphics::Buffer::IndexBuffer>& indexBuffer)
	{
		vertexBuffer->bind();
			indexBuffer->bind();
				s_RendererAPI->drawIndexed(indexBuffer->count());
			indexBuffer->release();
		vertexBuffer->release();
	}
}
