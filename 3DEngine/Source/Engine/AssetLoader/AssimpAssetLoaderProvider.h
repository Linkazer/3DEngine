#pragma once
#include <concepts>
#include <string>

#include <Engine\AssetLoader\IAssetLoaderProvider.h>
#include <Rendering\Mesh\MeshModel.h>
#include <Rendering\Mesh\MeshData.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class AssimpAssetLoaderProvider : public IAssetLoaderProvider
{
public :
	AssimpAssetLoaderProvider() = default;
	~AssimpAssetLoaderProvider() override = default;

	std::vector<MeshData> LoadMesh(const std::string path) const override;

private :
	void ProcessNode(std::vector<MeshData>* meshes, const aiNode* node, const aiScene* scene) const;
	MeshData ProcessMesh(const aiMesh* mesh, const aiScene* scene) const;
};

