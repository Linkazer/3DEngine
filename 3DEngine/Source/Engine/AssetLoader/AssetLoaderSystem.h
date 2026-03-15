#pragma once
#include <concepts>
#include <string>

#include <Rendering\Mesh\MeshModel.h>
#include <Rendering\Mesh\MeshData.h>
#include <Engine\AssetLoader\IAssetLoaderProvider.h>

class AssetLoaderSystem
{
public :
	AssetLoaderSystem();
	~AssetLoaderSystem() = default;

	static const AssetLoaderSystem& GetInstance();
	AssetLoaderSystem(const AssetLoaderSystem&) = delete;
	AssetLoaderSystem& operator=(const AssetLoaderSystem&) = delete;

	std::vector<MeshData> LoadMesh(const std::string path) const;

private :
	std::unique_ptr<IAssetLoaderProvider> assetLoaderProvider;
};