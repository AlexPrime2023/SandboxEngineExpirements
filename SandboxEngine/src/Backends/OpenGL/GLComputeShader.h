#pragma once
#include "GLShader.h"

namespace Sandbox::Backends::OpenGL
{
    class GLComputeShader : public GLShader
    {
    public:
        GLComputeShader() = default;
        GLComputeShader(const std::string& computeShaderPath);

        void dispatch(GLuint numGroupsX, GLuint numGroupsY, GLuint numGroupsZ, GLbitfield memoryBarrierFlags = GL_SHADER_IMAGE_ACCESS_BARRIER_BIT) const;
    };
}