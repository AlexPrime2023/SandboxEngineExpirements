#pragma once

#include "Core/Application.h"
#include "Core/GFLWWindowImpl.h"
#include "Core/EnvironmentBaker.h"

#include "Backends/OpenGL/GLVertexBuffer.h"
#include "Backends/OpenGL/GLIndexBuffer.h"
#include "Backends/OpenGL/GLProgramShader.h"

#include "Scenes/Camera/Camera3D.h"
#include "Scenes/Camera/GameCamera3D.h"

#include "Scenes/GeometryTriangulation/GeometryTriangulation.h"
#include "Scenes/SkyBox.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Backends/OpenGL/GLCubemapTexture.h"

namespace Sandbox
{
	class TestApp : public Core::Application
	{
	public:
		TestApp();
		~TestApp();

		// TODO: Move to Application
		void run() override;

	protected:
		// TODO: Move to Application
		void close() override;

		void init() override;
		void update(float deltaTime) override;
		void render() override;

	private:
		void OnEvent(Core::Event::Event& e);

		void renderFrame();

	private:
		Scene::Camera3D* m_camera;
		Scene::GameCamera3D* m_gameCamera;

		Core::GLFWWindowImpl* m_window;

		bool m_isRunning = false;

		std::shared_ptr<Backends::OpenGL::GLProgramShader> m_shader;
		std::shared_ptr<Backends::OpenGL::GLProgramShader> m_skyBoxShader;

		// Cubemap
		std::unique_ptr<Scene::SkyBox> m_skyBox;

		std::unique_ptr<Sandbox::Core::EnvironmentBaker> m_environmentBaker;

		std::shared_ptr<Backends::OpenGL::GLCubemapTexture> m_irradianceMap;
		std::shared_ptr<Backends::OpenGL::GLCubemapTexture> m_reflectanceMap;
		// Cubemap

		std::unique_ptr<Sandbox::Scene::GeometryTriangulated> m_geometryTriangulated;
	};
}