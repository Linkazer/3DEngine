#pragma once
#include <concepts>
#include <string>

#include <Engine\AssetLoader\IAssetLoaderProvider.h>
#include <Engine\AssetLoader\MeshLoadedData.h>
#include <Engine\AssetLoader\MaterialLoadedData.h>
#include <Engine\AssetLoader\TextureLoadedData.h>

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

	// Load Texture

private :
	void ProcessNode(MeshModelLoadedData* model, const aiNode* node, const aiScene* scene) const;
	MeshLoadedData ProcessMesh(MeshModelLoadedData* model, const aiMesh* mesh, const aiScene* scene) const;

	MaterialLoadedData ProcessMaterial(const aiMaterial& material, std::string directoryPath) const;
	void ProcessMaterialTextures(MaterialLoadedData& loadedMaterial, const aiMaterial& material, aiTextureType textureType, std::string directoryPath) const;
};

