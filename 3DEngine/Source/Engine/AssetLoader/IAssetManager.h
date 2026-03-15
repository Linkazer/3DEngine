#pragma once
#include <concepts>
#include <string>

#include <Rendering\Mesh\MeshModel.h>

template <class MeshType>
	requires std::derived_from<MeshType, MeshModel>
class IAssetManager
{
public :
	IAssetManager() = default;
	virtual ~IAssetManager() = default;

	virtual MeshType* GetOrLoad(const std::string path) = 0;
};

