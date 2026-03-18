#pragma once
#include <concepts>
#include <string>
#include <memory>

#include <Engine\AssetLoader\MeshModelLoadedData.h>
#include <Engine\AssetLoader\TextureLoadedData.h>

class IAssetLoaderProvider
{
public :
	IAssetLoaderProvider() = default;
	virtual ~IAssetLoaderProvider() = default;

	virtual MeshModelLoadedData LoadMesh(const std::string path) const = 0;
	virtual TextureLoadedData LoadTexture(const std::string path) const = 0;
};
