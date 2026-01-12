#include "GLShader.h"
#include <Utils/Logger/Log.h>

namespace Sandbox::Backends::OpenGL
{
	GLShader::~GLShader()
	{
		glDeleteProgram(m_shaderId);
	}

	void GLShader::bind() const
	{
		glUseProgram(m_shaderId);
	}

	void GLShader::release() const
	{
		glUseProgram(0);
	}

	void GLShader::setInt(const std::string& name, int value)
	{
		glUniform1i(glGetUniformLocation(m_shaderId, name.c_str()), value);
	}

	void GLShader::setIntArray(const std::string& name, int* values, uint32_t count)
	{
		glUniform1iv(glGetUniformLocation(m_shaderId, name.c_str()), count, values);
	}

	void GLShader::setFloat(const std::string& name, float value)
	{
		glUniform1f(glGetUniformLocation(m_shaderId, name.c_str()), value);
	}

	void GLShader::setVec2(const std::string& name, const glm::vec2& value)
	{
		glUniform2f(glGetUniformLocation(m_shaderId, name.c_str()), value.x, value.y);
	}

	void GLShader::setVec3(const std::string& name, const glm::vec3& value)
	{
		glUniform3f(glGetUniformLocation(m_shaderId, name.c_str()), value.x, value.y, value.z);
	}

	void GLShader::setVec4(const std::string& name, const glm::vec4& value)
	{
		glUniform4f(glGetUniformLocation(m_shaderId, name.c_str()), value.x, value.y, value.z, value.w);
	}

	void GLShader::setMat3(const std::string& name, const glm::mat3& matrix)
	{
		glUniformMatrix3fv(glGetUniformLocation(m_shaderId, name.c_str()), 1, GL_FALSE, glm::value_ptr(matrix));
	}

	void GLShader::setMat4(const std::string& name, const glm::mat4& matrix)
	{
		glUniformMatrix4fv(glGetUniformLocation(m_shaderId, name.c_str()), 1, GL_FALSE, glm::value_ptr(matrix));
	}

	bool GLShader::checkCompilationOrLinking(unsigned int id, unsigned int statusType, unsigned int infoLogType, const std::string& errorMessage)
	{
		GLint success;
		char infoLog[1024];

		glGetShaderiv(id, statusType, &success);
		if (!success)
		{
			glGetShaderInfoLog(id, 1024, nullptr, infoLog);
			LOG_ERROR(errorMessage + ": " + std::string(infoLog));
			return false;
		}
		return true;
	}

	bool GLShader::isCompiledShaders(const std::string& source, ShaderType shaderType, unsigned int& shaderId)
	{
		const char* shaderCode = source.c_str();
		shaderId = glCreateShader(ShaderTypeToGLenum(shaderType));
		glShaderSource(shaderId, 1, &shaderCode, NULL);
		glCompileShader(shaderId);

		return checkCompilationOrLinking(shaderId, GL_COMPILE_STATUS, GL_INFO_LOG_LENGTH, "Shader compilation failed");
	}

	bool GLShader::isLinkProgramSuccess(const std::vector<unsigned int>& shaders)
	{
		GLuint programID = glCreateProgram();

		for (GLuint shader : shaders)
		{
			glAttachShader(programID, shader);
		}

		glLinkProgram(programID);

		bool linkSuccess = checkCompilationOrLinking(programID, GL_LINK_STATUS, GL_INFO_LOG_LENGTH, "Program linking failed");

		for (GLuint shader : shaders)
		{
			glDetachShader(programID, shader);
			glDeleteShader(shader);
		}

		m_shaderId = programID;
		return linkSuccess;
	}

	GLenum GLShader::ShaderTypeToGLenum(ShaderType shaderType)
	{
		switch (shaderType)
		{
		case ShaderType::Vertex:
			return GL_VERTEX_SHADER;
			break;
		case ShaderType::Fragment:
			return GL_FRAGMENT_SHADER;
			break;
		case ShaderType::Geometry:
			return GL_GEOMETRY_SHADER;
			break;
		case ShaderType::Compute:
			return GL_COMPUTE_SHADER;
			break;
		}
	}
}
