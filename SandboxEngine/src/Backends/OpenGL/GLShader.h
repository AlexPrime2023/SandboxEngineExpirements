#pragma once
#include "Graphics/Shaders/Shader.h"

namespace Sandbox::Backends::OpenGL
{
	class GLShader : public Graphics::Shaders::Shader
	{
	public:
		~GLShader();

		void bind() const;
		void release() const;

		void setInt(const std::string& name, int value) override;
		void setIntArray(const std::string& name, int* values, uint32_t count) override;
		void setFloat(const std::string& name, float value) override;
		void setVec2(const std::string& name, const glm::vec2& value) override;
		void setVec3(const std::string& name, const glm::vec3& value) override;
		void setVec4(const std::string& name, const glm::vec4& value) override;
		void setMat3(const std::string& name, const glm::mat3& matrix) override;
		void setMat4(const std::string& name, const glm::mat4& matrix) override;

	protected:
		bool checkCompilationOrLinking(unsigned int id, unsigned int statusType, unsigned int infoLogType, const std::string& errorMessage);

		bool isCompiledShaders(const std::string& source, ShaderType shaderType, unsigned int& shaderId);
		bool isLinkProgramSuccess(const std::vector<unsigned int>& shaders);

	protected:
		GLenum ShaderTypeToGLenum(ShaderType shaderType);

	protected:
		unsigned int m_shaderId = 0;
	};
}
