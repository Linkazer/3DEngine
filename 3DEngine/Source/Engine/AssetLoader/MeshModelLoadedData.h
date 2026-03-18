#pragma once
#include <vector>
#include <string>
#include <Engine\AssetLoader\MeshLoadedData.h>
#include <Engine\AssetLoader\MaterialLoadedData.h>

struct MeshModelLoadedData
{
	std::string id;
	std::vector<MeshLoadedData> meshes;
	std::vector< MaterialLoadedData> materials;
};