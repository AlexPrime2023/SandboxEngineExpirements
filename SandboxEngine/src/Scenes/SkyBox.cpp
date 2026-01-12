#include "SkyBox.h"

#include <Backends/OpenGL/GLVertexBuffer.h>

namespace Sandbox::Scene
{
	SkyBox::SkyBox(const std::shared_ptr<Core::CubemapTexture>& texture)
		: m_texture(texture)
	{
        initialize();
	}

	void SkyBox::initialize()
	{
        float vertices[] = {
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };
	
        m_vertexBuffer = std::make_shared<Backends::OpenGL::GLVertexBuffer>();
        m_vertexBuffer->create();
        m_vertexBuffer->bind();
        m_vertexBuffer->allocate(vertices, sizeof(vertices));

        Graphics::Buffer::VertexBufferLayout layout;
        layout.addElement({ Graphics::Buffer::ShaderDataType::Float3, "a_position" });
        m_vertexBuffer->setLayout(layout);
        m_vertexBuffer->configureAttributes();

        m_vertexBuffer->release();
    }

	void SkyBox::bind() const
	{
        m_vertexBuffer->bind();
        if (m_texture) {
            m_texture->bind();
        }
	}

	void SkyBox::release() const
	{
        if (m_texture) {
            m_texture->release();
        }
        m_vertexBuffer->release();
	}
}

