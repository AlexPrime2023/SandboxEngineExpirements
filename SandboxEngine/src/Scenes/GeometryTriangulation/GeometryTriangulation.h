#pragma once

#include <string>
#include <memory>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Scenes/GeometryTriangulation/Mesh.h"

namespace Sandbox::Scene
{
	class GeometryTriangulated
	{
	public:
		GeometryTriangulated(const std::string& path);
		~GeometryTriangulated() = default;

	public:
		const std::vector<std::unique_ptr<Scene::Mesh>>& meshes() const { return m_meshes; }

	private:
		void processNode(aiNode* node, const aiScene* scene);
		void processMesh(aiMesh* mesh, const aiScene* scene);

	private:
		std::vector<std::unique_ptr<Scene::Mesh>> m_meshes;
	};
}