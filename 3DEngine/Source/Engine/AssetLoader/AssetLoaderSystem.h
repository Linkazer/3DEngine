#pragma once
#include <concepts>
#include <string>

#include <Engine\AssetLoader\MeshModelLoadedData.h>
#include <Engine\AssetLoader\TextureLoadedData.h>
#include <Engine\AssetLoader\IAssetLoaderProvider.h>

class AssetLoaderSystem
{
public :
	AssetLoaderSystem();
	~AssetLoaderSystem() = default;

	static const AssetLoaderSystem& GetInstance();
	AssetLoaderSystem(const AssetLoaderSystem&) = delete;
	AssetLoaderSystem& operator=(const AssetLoaderSystem&) = delete;

	MeshModelLoadedData LoadMesh(const std::string path) const;
	TextureLoadedData LoadTexture(const std::string path) const;
	// Load Material
	// Load Texture

private :
	std::unique_ptr<IAssetLoaderProvider> assetLoaderProvider;
};