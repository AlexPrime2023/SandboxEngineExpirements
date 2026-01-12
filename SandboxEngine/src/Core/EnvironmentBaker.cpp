#include "EnvironmentBaker.h"

#include "Backends/OpenGL/GLHDRTexture.h"
#include "Utils/Logger/Log.h"

namespace Sandbox::Core
{
	EnvironmentBaker::EnvironmentBaker(const std::string& panoramaCSPath, const std::string& irradianceCSPath, const std::string& prefilterCSPath)
	{
		m_panoramaCS = std::make_unique<Backends::OpenGL::GLComputeShader>(panoramaCSPath);
		m_irradianceCS = std::make_unique<Backends::OpenGL::GLComputeShader>(irradianceCSPath);
		m_prefilterCS = std::make_unique<Backends::OpenGL::GLComputeShader>(prefilterCSPath);
	}

	EnvironmentMaps EnvironmentBaker::bakeFromHDRI(const std::string& hdrPath, int environmentSize, int irradianceSize, int prefilterSize)
	{
		EnvironmentMaps out{};

		out.environment = panoramaToCubemap(hdrPath, environmentSize);
		out.irradiance = buildIrradiance(out.environment, irradianceSize);
		out.prefiltered = buildPrefiltered(out.environment, prefilterSize);

		return out;
	}

	std::shared_ptr<Backends::OpenGL::GLCubemapTexture> EnvironmentBaker::panoramaToCubemap(const std::string& hdrPath, int cubemapFaceSize)
	{
		Backends::OpenGL::GLHDRTexture hdrTexture(hdrPath);

		auto cubemap = std::make_shared<Sandbox::Backends::OpenGL::GLCubemapTexture>();
		cubemap->create(cubemapFaceSize, GL_RGBA, GL_FLOAT);

		struct ConstBufferData {
			uint32_t faceIndex;
			uint32_t faceSize;
		};

		m_panoramaCS->bind();

		Backends::OpenGL::GLUniformBuffer uniformBuffer;
		uniformBuffer.create(sizeof(ConstBufferData), 0);
		uniformBuffer.bind();

		const int numGroups = (cubemapFaceSize + 16 - 1) / 16;

		for (uint32_t faceIndex = 0; faceIndex < 6; ++faceIndex)
		{
			ConstBufferData uboData = { faceIndex, static_cast<uint32_t>(cubemapFaceSize) };
			uniformBuffer.update(&uboData, sizeof(ConstBufferData));

			hdrTexture.bind(0);

			glBindImageTexture(0, cubemap->id(), 0, GL_FALSE, faceIndex, GL_WRITE_ONLY, GL_RGBA32F);

			m_panoramaCS->dispatch(numGroups, numGroups, 1);
		}

		uniformBuffer.release();
		m_panoramaCS->release();

		uniformBuffer.destroy();

		LOG_INFO("HDRI texture successfully sliced into a cubemap.");

		return cubemap;
	}

	std::shared_ptr<Backends::OpenGL::GLCubemapTexture> EnvironmentBaker::buildIrradiance(const std::shared_ptr<Backends::OpenGL::GLCubemapTexture>& enviromentTexture, int irradianceFaceSize)
	{
		auto irradianceMap = std::make_shared<Sandbox::Backends::OpenGL::GLCubemapTexture>();
		irradianceMap->create(irradianceFaceSize, GL_RGBA, GL_FLOAT);

		// Uniform buffer для передачи данных
		struct ConstBufferData {
			uint32_t faceIndex;
			uint32_t faceSize;
		};

		// TODO: To general UBO
		Backends::OpenGL::GLUniformBuffer uniformBuffer;
		uniformBuffer.create(sizeof(ConstBufferData), 0);
		uniformBuffer.bind();

		m_irradianceCS->bind();

		const int numGroups = (irradianceFaceSize + 16 - 1) / 16;

		for (uint32_t faceIndex = 0; faceIndex < 6; ++faceIndex)
		{
			ConstBufferData uboData = { faceIndex, static_cast<uint32_t>(irradianceFaceSize) };
			uniformBuffer.update(&uboData, sizeof(ConstBufferData));

			enviromentTexture->bind(0);
			glBindImageTexture(0, irradianceMap->id(), 0, GL_FALSE, faceIndex, GL_WRITE_ONLY, GL_RGBA32F);

			m_irradianceCS->dispatch(numGroups, numGroups, 1);
		}

		uniformBuffer.release();
		m_irradianceCS->release();

		uniformBuffer.destroy();

		/*
		// Checking and saving edges
		for (uint32_t faceIndex = 0; faceIndex < 6; ++faceIndex)
		{
			std::vector<float> faceData(irradianceFaceSize* irradianceFaceSize * 4);
			glBindTexture(GL_TEXTURE_CUBE_MAP, m_irradianceMap->id());
			glGetTexImage(GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceIndex, 0, GL_RGBA, GL_FLOAT, faceData.data());
			glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

			LOG_INFO("Read data for face: " + std::to_string(faceIndex));

			// Normalization of data for storage
			std::vector<uint8_t> imageData(irradianceFaceSize* irradianceFaceSize * 4);
			for (size_t i = 0; i < faceData.size(); ++i) {
				imageData[i] = static_cast<uint8_t>(std::clamp(faceData[i] * 255.0f, 0.0f, 255.0f));
			}

			// Save the texture
			std::string filename = "cubemap_face_" + std::to_string(faceIndex) + ".png";
			if (stbi_write_png(filename.c_str(), irradianceFaceSize, irradianceFaceSize, 4, imageData.data(), irradianceFaceSize * 4)) {
				LOG_INFO("Saved face to: " + filename);
			}
			else {
				LOG_ERROR("Failed to save face: " + filename);
			}
		}
		*/

		LOG_INFO("Irradiance map successfully generated.");

		return irradianceMap;
	}

	std::shared_ptr<Backends::OpenGL::GLCubemapTexture> EnvironmentBaker::buildPrefiltered(const std::shared_ptr<Backends::OpenGL::GLCubemapTexture>& enviromentTexture, int reflectanceFaceSize)
	{
		int maxMipLevels = static_cast<int>(std::log2(reflectanceFaceSize)) + 1;

		auto reflectanceMap = std::make_shared<Sandbox::Backends::OpenGL::GLCubemapTexture>();

		reflectanceMap->create(reflectanceFaceSize, GL_RGBA, GL_FLOAT);

		glBindTexture(GL_TEXTURE_CUBE_MAP, reflectanceMap->id());

		// 1. Allocate storage for ALL mip levels (otherwise, writing to mipLevel>0 may be invalid).
		glBindTexture(GL_TEXTURE_CUBE_MAP, reflectanceMap->id());
		glTexStorage2D(GL_TEXTURE_CUBE_MAP, maxMipLevels, GL_RGBA32F, reflectanceFaceSize, reflectanceFaceSize);

		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
		glBindTexture(GL_TEXTURE_CUBE_MAP, 0);

		struct ConstBufferData {
			uint32_t faceIndex;
			uint32_t faceSize;
			float roughness;
		};

		Backends::OpenGL::GLUniformBuffer uniformBuffer;
		uniformBuffer.create(sizeof(ConstBufferData), 0);
		uniformBuffer.bind();

		m_prefilterCS->bind();

		for (int mipLevel = 0; mipLevel < maxMipLevels; ++mipLevel) {
			int mipSize = std::max(1, reflectanceFaceSize >> mipLevel);
			const float roughness = (maxMipLevels == 1) ? 0.0f : static_cast<float>(mipLevel) / static_cast<float>(maxMipLevels - 1);

			const int numGroups = (mipSize + 16 - 1) / 16;

			for (uint32_t faceIndex = 0; faceIndex < 6; ++faceIndex) {
				ConstBufferData uboData = { faceIndex, static_cast<uint32_t>(mipSize), roughness };
				uniformBuffer.update(&uboData, sizeof(ConstBufferData));

				enviromentTexture->bind(0);
				glBindImageTexture(0, reflectanceMap->id(), mipLevel, GL_FALSE, faceIndex, GL_WRITE_ONLY, GL_RGBA32F);

				m_prefilterCS->dispatch(numGroups, numGroups, 1);
			}
		}

		uniformBuffer.release();
		m_prefilterCS->release();

		uniformBuffer.destroy();

		LOG_INFO("Reflectance map successfully generated.");
		return reflectanceMap;
	}
}
