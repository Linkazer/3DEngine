#pragma once
#include <concepts>
#include <string>
#include <memory>

#include <Engine\AssetManagement\AssetLoader\Common\Data\MeshModelLoadedData.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\TextureLoadedData.h>

class IAssetLoaderProvider
{
public :
	IAssetLoaderProvider() = default;
	virtual ~IAssetLoaderProvider() = default;

	virtual MeshModelLoadedData LoadMesh(const std::string path) const = 0;
	virtual TextureLoadedData LoadTexture(const std::string path) const = 0;
};
