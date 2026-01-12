#include "GeometryTriangulation.h"

#include "Utils/Logger/Log.h"
#include "Utils/Filesystem/PathResolver.h"

#include "Backends/OpenGL/GLTexture.h"

namespace Sandbox::Scene
{
	GeometryTriangulated::GeometryTriangulated(const std::string& path)
	{
		Assimp::Importer importer;

		const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);

		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
			LOG_ERROR("Error loading model: " + std::string(importer.GetErrorString()));
			return;
		}

		LOG_INFO("Num meshes: " + std::to_string(scene->mRootNode->mNumMeshes));

		processNode(scene->mRootNode, scene);
	}

	void GeometryTriangulated::processNode(aiNode* node, const aiScene* scene)
	{
		for (unsigned int i = 0; i < node->mNumMeshes; i++) {
			aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
			processMesh(mesh, scene);
		}

		for (unsigned int i = 0; i < node->mNumChildren; i++) {
			processNode(node->mChildren[i], scene);
		}
	}

	void GeometryTriangulated::processMesh(aiMesh* mesh, const aiScene* scene)
	{
		std::vector<Scene::Vertex> vertices;
		std::vector<uint32_t> indices;

		for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
		{
			glm::vec3 position = { mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z };

			glm::vec3 normal = { 0.0f, 0.0f, 0.0f };
			if (mesh->HasNormals()) {
				normal = { mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z };
			}

			glm::vec2 texCoord = { 0.0f, 0.0f };
			if (mesh->mTextureCoords[0]) {
				texCoord = { mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y };
			}

			glm::vec3 tangentSpace = { 0.0f, 0.0f, 0.0f };
			if (mesh->HasTangentsAndBitangents()) {
				tangentSpace = { mesh->mTangents[i].x, mesh->mTangents[i].y, mesh->mTangents[i].z };
			}

			vertices.push_back({ position, normal, texCoord, tangentSpace });
		}

		for (unsigned int i = 0; i < mesh->mNumFaces; ++i) {
			aiFace face = mesh->mFaces[i];
			for (unsigned int j = 0; j < face.mNumIndices; j++) {
				indices.push_back(face.mIndices[j]);
			}
		}

		std::shared_ptr<Core::Texture> diffuseTexture = nullptr;
		std::shared_ptr<Core::Texture> aoTexture = nullptr;
		std::shared_ptr<Core::Texture> emissiveTexture = nullptr;
		std::shared_ptr<Core::Texture> metalnessTexture = nullptr;
		std::shared_ptr<Core::Texture> normalTexture = nullptr;

		if (mesh->mMaterialIndex >= 0)
		{
			aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

			aiString diffuseTexturePath;
			if (material->GetTexture(aiTextureType_DIFFUSE, 0, &diffuseTexturePath) == AI_SUCCESS) {
				std::string fullPath = PathResolver::resolve(diffuseTexturePath.C_Str());
				diffuseTexture = std::make_shared<Backends::OpenGL::GLTexture>(fullPath);
			}

			aiString aoTexturePath;
			if (material->GetTexture(aiTextureType_LIGHTMAP, 0, &aoTexturePath) == AI_SUCCESS) {
				std::string fullPath = PathResolver::resolve(aoTexturePath.C_Str());
				aoTexture = std::make_shared<Backends::OpenGL::GLTexture>(fullPath);
			}

			aiString emissiveTexturePath;
			if (material->GetTexture(aiTextureType_EMISSIVE, 0, &emissiveTexturePath) == AI_SUCCESS) {
				std::string fullPath = PathResolver::resolve(emissiveTexturePath.C_Str());
				emissiveTexture = std::make_shared<Backends::OpenGL::GLTexture>(fullPath);
			}

			aiString metalnessTexturePath;
			if (material->GetTexture(aiTextureType_METALNESS, 0, &metalnessTexturePath) == AI_SUCCESS) {
				std::string fullPath = PathResolver::resolve(metalnessTexturePath.C_Str());
				metalnessTexture = std::make_shared<Backends::OpenGL::GLTexture>(fullPath);
			}

			aiString normalTexturePath;
			if (material->GetTexture(aiTextureType_NORMALS, 0, &normalTexturePath) == AI_SUCCESS) {
				std::string fullPath = PathResolver::resolve(normalTexturePath.C_Str());
				normalTexture = std::make_shared<Backends::OpenGL::GLTexture>(fullPath);
			}
		}

		m_meshes.push_back(std::make_unique<Scene::Mesh>(vertices, indices, diffuseTexture, aoTexture, emissiveTexture, metalnessTexture, normalTexture));
	}
}
