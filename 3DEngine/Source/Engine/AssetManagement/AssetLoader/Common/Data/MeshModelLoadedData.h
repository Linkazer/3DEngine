#pragma once
#include <vector>
#include <string>

#include <Engine\AssetManagement\AssetLoader\Common\Data\MeshLoadedData.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\MaterialLoadedData.h>

struct MeshModelLoadedData
{
	std::string path;
	std::vector<MeshLoadedData> meshes;
	std::vector<MaterialLoadedData> materials;
};