#include "GLShader.h"

namespace Sandbox::Backends::OpenGL
{
    class GLProgramShader : public GLShader
    {
    public:
        GLProgramShader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath);
    };
}