#include "GLComputeShader.h"

#include "Utils/Logger/Log.h"

namespace Sandbox::Backends::OpenGL
{
	GLComputeShader::GLComputeShader(const std::string& computeShaderPath)
	{
		// 1. Load shaders from source file
		std::ifstream cShaderFile;

		cShaderFile.open(computeShaderPath);

		if (!cShaderFile.is_open() || !cShaderFile.is_open()) {
			LOG_ERROR("Can't open shader file " + computeShaderPath);
			return;
		}

		std::stringstream cShaderStream;
		cShaderStream << cShaderFile.rdbuf();

		cShaderFile.close();

		std::string computeShaderCode = cShaderStream.str();

		// 2. Compile shader
		GLuint computeShaderID;
		if (!isCompiledShaders(computeShaderCode, ShaderType::Compute, computeShaderID))
		{
			LOG_ERROR("Failed to compile compute shader: " + computeShaderPath);
			return;
		}

		std::vector<GLuint> shaders = { computeShaderID };
		if (!isLinkProgramSuccess(shaders))
		{
			LOG_ERROR("Failed to link compute shader program.");
			return;
		}

		LOG_INFO("Compute shader program successfully created with ID: " + std::to_string(m_shaderId));
	}

	void GLComputeShader::dispatch(GLuint numGroupsX, GLuint numGroupsY, GLuint numGroupsZ, GLbitfield memoryBarrierFlags) const
	{
		glDispatchCompute(numGroupsX, numGroupsY, numGroupsZ);
		glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_FETCH_BARRIER_BIT);
	}
}
