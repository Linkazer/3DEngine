#include "AssetLoaderSystem.h"

#include <Engine\AssetLoader\AssimpAssetLoaderProvider.h>

static AssetLoaderSystem* assetLoaderSystem;

const AssetLoaderSystem& AssetLoaderSystem::GetInstance()
{
	assert(assetLoaderSystem && "AssetLoaderSystem not initialized!");
	return *assetLoaderSystem;
}

AssetLoaderSystem::AssetLoaderSystem()
{
	assetLoaderSystem = this;
	//CODE REVIEW : Option to handle multiple asset loaders
	assetLoaderProvider = std::make_unique<AssimpAssetLoaderProvider>();
}

std::vector<MeshData> AssetLoaderSystem::LoadMesh(const std::string path) const
{
	return assetLoaderProvider->LoadMesh(path);
}