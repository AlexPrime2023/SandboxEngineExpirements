#pragma once

#include "string"

#include "Backends/OpenGL/GLCubemapTexture.h"
#include "Backends/OpenGL/GLComputeShader.h"
#include "Backends/OpenGL/GLUniformBuffer.h"

namespace Sandbox::Core
{
    struct EnvironmentMaps 
    {
        std::shared_ptr<Backends::OpenGL::GLCubemapTexture> environment; // HDRI to cubemap
        std::shared_ptr<Backends::OpenGL::GLCubemapTexture> irradiance; // diffuse IBL
        std::shared_ptr<Backends::OpenGL::GLCubemapTexture> prefiltered; // specular IBL (mips = roughness)
    };
}

namespace Sandbox::Core
{
    class EnvironmentBaker
    {
    public:
        EnvironmentBaker(const std::string& panoramaCSPath, const std::string& irradianceCSPath, const std::string& prefilterCSPath);
        ~EnvironmentBaker() = default;

    public:
        EnvironmentMaps bakeFromHDRI(const std::string& hdrPath, int environmentSize, int irradianceSize, int prefilterSize);

    private:
        std::shared_ptr<Backends::OpenGL::GLCubemapTexture> panoramaToCubemap(const std::string& hdrPath, int cubemapFaceSize);
        std::shared_ptr<Backends::OpenGL::GLCubemapTexture> buildIrradiance(const std::shared_ptr<Backends::OpenGL::GLCubemapTexture>& enviromentTexture, int irradianceFaceSize);
        std::shared_ptr<Backends::OpenGL::GLCubemapTexture> buildPrefiltered(const std::shared_ptr<Backends::OpenGL::GLCubemapTexture>& enviromentTexture, int reflectanceFaceSize);

    private:
        std::unique_ptr<Backends::OpenGL::GLComputeShader> m_panoramaCS;
        std::unique_ptr < Backends::OpenGL::GLComputeShader> m_irradianceCS;
        std::unique_ptr < Backends::OpenGL::GLComputeShader> m_prefilterCS;
    };
}