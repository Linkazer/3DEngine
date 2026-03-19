#pragma once
#include <concepts>
#include <string>

#include <Engine\AssetManagement\AssetLoader\Common\IAssetLoaderProvider.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\MeshModelLoadedData.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\MaterialLoadedData.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\TextureLoadedData.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class AssimpAssetLoaderProvider : public IAssetLoaderProvider
{
public :
	AssimpAssetLoaderProvider() = default;
	~AssimpAssetLoaderProvider() override = default;

	MeshModelLoadedData LoadMesh(const std::string path) const override;
	TextureLoadedData LoadTexture(const std::string path) const override;

private :
	void ProcessNode(MeshModelLoadedData& model, const aiNode& node, const aiScene& scene) const;
	MeshLoadedData ProcessMesh(MeshModelLoadedData& model, const aiMesh& mesh, const aiScene& scene) const;

	MaterialLoadedData ProcessMaterial(const aiMaterial& material, std::string directoryPath) const;
	void ProcessMaterialTextures(MaterialLoadedData& loadedMaterial, const aiMaterial& material, const aiTextureType& textureType, std::string directoryPath) const;
};

