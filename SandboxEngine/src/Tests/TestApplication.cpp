#include "TestApplication.h"

#include "Core/GraphicsAPI.h"
#include "Graphics/RendererAPI.h"
#include "Renderer/Renderer.h"

#include "Utils/Logger/Log.h"
#include "Utils/Filesystem/PathResolver.h"

#include "Core/EventSystem/MouseEvent.h"
#include "Core/EventSystem/KeyEvent.h"

#include "Backends/OpenGL/GLTexture.h"
#include "Backends/OpenGL/GLHDRTexture.h"

#include "Backends/OpenGL/GLComputeShader.h"

#include "Backends/OpenGL/GLUniformBuffer.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace Sandbox
{
	// Utils
	void saveReflectanceMap(GLuint reflectanceMapID, int baseSize) 
	{
		glBindTexture(GL_TEXTURE_CUBE_MAP, reflectanceMapID);

		int maxMipLevels = static_cast<int>(std::log2(baseSize)) + 1;

		for (int mipLevel = 0; mipLevel < maxMipLevels; ++mipLevel) {
			int mipSize = baseSize >> mipLevel;

			for (int faceIndex = 0; faceIndex < 6; ++faceIndex) 
			{
				std::vector<float> faceData(mipSize * mipSize * 4);
				glGetTexImage(GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceIndex, mipLevel, GL_RGBA, GL_FLOAT, faceData.data());

				std::vector<uint8_t> imageData(mipSize * mipSize * 4);
				for (size_t i = 0; i < faceData.size(); ++i) {
					imageData[i] = static_cast<uint8_t>(std::clamp(faceData[i] * 255.0f, 0.0f, 255.0f));
				}

				std::string filename = "reflectance_face_" + std::to_string(faceIndex) + "_mip_" + std::to_string(mipLevel) + ".png";

				if (stbi_write_png(filename.c_str(), mipSize, mipSize, 4, imageData.data(), mipSize * 4)) {
					std::cout << "Saved: " << filename << std::endl;
				}
				else {
					std::cerr << "Failed to save: " << filename << std::endl;
				}
			}
		}

		glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
	}
	// Utils

	TestApp::TestApp()
	{
		init();
	}

	TestApp::~TestApp()
	{
		close();

		delete m_window;
		delete m_camera;
		delete m_gameCamera;
	}

	void TestApp::run()
	{
		m_isRunning = true;

		while (m_isRunning)
		{
			// Process Input

			// Update
			m_window->update();

			// Render
			render();
		}
	}

	void TestApp::close()
	{
		m_isRunning = false;
	}

	void TestApp::init()
	{
		// Logger init
		Log::init();

		// TODO: Path from exe
		// Content folder init
		PathResolver::setBasePath("F:\\repos\\SandboxEngine\\content");

		// Window
		m_window = new Core::GLFWWindowImpl(Core::Window::WindowData("Test Window", 1280, 720));
		m_window->setEvenCallback([=](Core::Event::Event& e) { OnEvent(e); });

		// Models
		m_shader = std::make_shared<Backends::OpenGL::GLProgramShader>(PathResolver::resolve("shaders/default_1.vert"), PathResolver::resolve("shaders/default_1.frag"));
		m_skyBoxShader = std::make_shared<Backends::OpenGL::GLProgramShader>(PathResolver::resolve("shaders/skybox.vert"), PathResolver::resolve("shaders/skybox.frag"));

		m_geometryTriangulated = std::make_unique<Sandbox::Scene::GeometryTriangulated>(
			PathResolver::resolve("models/DamagedHelmet.gltf")
		);

		// Camera
		const float aspectRatio = m_window->width() / m_window->height();
		m_camera = new Scene::Camera3D(45.0f, 1.7f, 1e-3f, 1e4f);
		m_camera->setPosition(glm::vec3(0.0f, 0.0f, -2.5f));

		m_gameCamera = new Scene::GameCamera3D(45.0f, 1.7f, 1e-3f, 1e4f);
		m_gameCamera->setPosition(glm::vec3(0.0f, 0.0f, 2.5f));

		// Renderer
		auto graphicsAPI = Graphics::GraphicsAPI::create();
		graphicsAPI->makeContextCurrent(m_window->nativeWindow());

		auto renderAPI = Graphics::RendererAPI::create();

		Renderer::Renderer::init(renderAPI);

		// Generate Cubemap
		m_environmentBaker = std::make_unique<Sandbox::Core::EnvironmentBaker>(
			PathResolver::resolve("shaders/panorama_to_cubemap.comp"),
			PathResolver::resolve("shaders/gen_irradiance_map.comp"),
			PathResolver::resolve("shaders/gen_reflection_map.comp")
		);

		auto environment = m_environmentBaker->bakeFromHDRI(
			PathResolver::resolve("textures/the_sky_is_on_fire_4k.hdr"),
			1024, // environment cubemap size
			128,  // irradiance size
			128   // prefiltered size
		);

		m_irradianceMap = environment.irradiance;
		m_reflectanceMap = environment.prefiltered;

		m_skyBox = std::make_unique<Scene::SkyBox>(environment.environment);
	}

	void TestApp::update(float deltaTime)
	{
	}

	void TestApp::render()
	{
		Renderer::Renderer::clearColor(glm::vec4(0.3f, 0.3f, 0.3f, 1.0f));
		Renderer::Renderer::clear();

		renderFrame();
	}

	void TestApp::OnEvent(Core::Event::Event& e)
	{
		if (e.eventType() == Core::Event::EventType::WindowClose)
			m_isRunning = false;

		if (e.eventType() == Core::Event::EventType::KeyPressed) {
			Core::Event::KeyPressedEvent& keyPressedEvent = dynamic_cast<Core::Event::KeyPressedEvent&>(e);

			// TODO: Move it out
			const float speed = 2.5f;
			const float fake60fps = 0.016f;
			switch (keyPressedEvent.GetKeyCode()) {
			case Core::Event::W:
				m_gameCamera->moveForward(speed * fake60fps);
				break;
			case Core::Event::S:
				m_gameCamera->moveBackward(speed * fake60fps);
				break;
			case Core::Event::A:
				m_gameCamera->moveLeft(speed * fake60fps);
				break;
			case Core::Event::D:
				m_gameCamera->moveRight(speed * fake60fps);
				break;
			}
		}

		if (e.eventType() == Core::Event::EventType::KeyReleased) {
			Core::Event::KeyReleasedEvent& keyReleasedEvent = dynamic_cast<Core::Event::KeyReleasedEvent&>(e);
		}
	}

	void TestApp::renderFrame()
	{
		//Renderer::Renderer::beginFrame();

		// Cubemap
		m_skyBoxShader->bind();

		m_skyBoxShader->setMat4("u_view", m_gameCamera->viewMatrix());
		m_skyBoxShader->setMat4("u_projection", m_gameCamera->projectionMatrix());

		if (m_skyBox) {
			glDepthFunc(GL_LEQUAL);
			m_skyBox->bind();

			m_skyBoxShader->setInt("u_skybox", 0);

			glDrawArrays(GL_TRIANGLES, 0, 36);
			m_skyBox->release();
			glDepthFunc(GL_LESS);
		}

		m_skyBoxShader->release();

		// Models
		m_shader->bind();

		m_shader->setMat4("u_view", m_gameCamera->viewMatrix());
		m_shader->setMat4("u_projection", m_gameCamera->projectionMatrix());

		m_shader->setVec4("u_color", glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));

		m_shader->setVec3("u_lightDirection", glm::vec3(1.0f, 1.0f, 1.0f));
		m_shader->setVec3("u_lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
		m_shader->setVec3("u_cameraPosition", m_gameCamera->position());

		for (auto& mesh : m_geometryTriangulated->meshes())
		{
			if (mesh)
			{
				mesh->setRotation(glm::vec3((float)glfwGetTime(), (float)glfwGetTime(), (float)glfwGetTime()));
				m_shader->setMat4("u_model", mesh->transformMatrix());

				if (mesh->diffuse())
				{
					mesh->diffuse()->bind(0);
					m_shader->setInt("u_diffuseTexture", 0);
				}

				if (mesh->ao())
				{
					mesh->ao()->bind(1);
					m_shader->setInt("u_aoTexture", 1);
				}

				if (mesh->emissive())
				{
					mesh->emissive()->bind(2);
					m_shader->setInt("u_emissiveTexture", 2);

					m_shader->setFloat("u_emissiveIntensity", 1.0f);
				}

				if (mesh->normal())
				{
					mesh->normal()->bind(3);
					m_shader->setInt("u_normalMap", 3);
				}

				if (mesh->metalness())
				{
					mesh->metalness()->bind(4);
					m_shader->setInt("u_metalRoughness", 4);
				}

				if (m_irradianceMap)
				{
					m_irradianceMap->bind(5);
					m_shader->setInt("u_irradianceMap", 5);
				}

				if (m_reflectanceMap)
				{
					m_reflectanceMap->bind(6);
					m_shader->setInt("u_reflectanceMap", 6);
				}

				Renderer::Renderer::render(mesh->vertexBuffer(), mesh->indexBuffer());

				if (mesh->diffuse())
				{
					mesh->diffuse()->release();
				}

				if (mesh->ao())
				{
					mesh->ao()->release();
				}

				if (mesh->emissive())
				{
					mesh->emissive()->release();
				}

				if (mesh->normal())
				{
					mesh->normal()->release();
				}

				if (mesh->metalness())
				{
					mesh->metalness()->release();
				}

				if (m_irradianceMap)
				{
					m_irradianceMap->release();
				}

				if (m_reflectanceMap)
				{
					m_reflectanceMap->release();
				}
			}
		}
		//Renderer::Renderer::endFrame();

		m_shader->release();
	}
}
