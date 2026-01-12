#include "GLProgramShader.h"
#include "Utils/Logger/Log.h"

namespace Sandbox::Backends::OpenGL
{
	GLProgramShader::GLProgramShader(const std::string& vertexShaderPath, const std::string& fragmentShaderPath)
	{
		// 1. Load shaders from source file
		// TODO Add method to read file as bytes and char array
		std::ifstream vShaderFile;
		std::ifstream fShaderFile;

		vShaderFile.open(vertexShaderPath);
		fShaderFile.open(fragmentShaderPath);

		if (!vShaderFile.is_open() || !fShaderFile.is_open()) {
			LOG_ERROR("Can't open shader file " + vertexShaderPath + " " + fragmentShaderPath);
			return;
		}

		std::stringstream vShaderStream;
		vShaderStream << vShaderFile.rdbuf();

		std::stringstream fShaderStream;
		fShaderStream << fShaderFile.rdbuf();

		vShaderFile.close();
		fShaderFile.close();

		std::string vertexShaderCode = vShaderStream.str();
		std::string fragmentShaderCode = fShaderStream.str();

		// 2. Compile shader
		GLuint vertexShaderID, fragmentShaderID;
		if (!isCompiledShaders(vertexShaderCode, ShaderType::Vertex, vertexShaderID))
		{
			LOG_ERROR("Failed to compile vertex shader: " + vertexShaderPath);
			return;
		}

		if (!isCompiledShaders(fragmentShaderCode, ShaderType::Fragment, fragmentShaderID))
		{
			LOG_ERROR("Failed to compile fragment shader: " + fragmentShaderPath);
			return;
		}

		// 3. Linking shader program
		std::vector<GLuint> shaders = { vertexShaderID, fragmentShaderID };
		if (!isLinkProgramSuccess(shaders))
		{
			LOG_ERROR("Failed to link shader program.");
			return;
		}

		LOG_INFO("Shader program successfully created with ID: " + std::to_string(m_shaderId));
	}
}
