#pragma once
#include <concepts>
#include <string>
#include <memory>

#include <Rendering\Mesh\MeshModel.h>

class IAssetLoaderProvider
{
public :
	IAssetLoaderProvider() = default;
	virtual ~IAssetLoaderProvider() = default;

	virtual std::vector<MeshData> LoadMesh(const std::string path) const = 0;
};
