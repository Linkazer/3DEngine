#pragma once
#include <concepts>
#include <string>

#include <Singleton.h>

#include <Engine\AssetManagement\AssetLoader\Common\IAssetLoaderProvider.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\MeshModelLoadedData.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\TextureLoadedData.h>

class AssetLoaderSystem : public Singleton<AssetLoaderSystem>
{
public :
	AssetLoaderSystem();
	~AssetLoaderSystem() = default;

	MeshModelLoadedData LoadMesh(const std::string path) const;
	TextureLoadedData LoadTexture(const std::string path) const;

private :
	std::unique_ptr<IAssetLoaderProvider> assetLoaderProvider;
};