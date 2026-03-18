#pragma once
#include <string>
#include <vector>

#include <Engine\AssetLoader\TextureLoadedData.h>

struct MaterialLoadedData
{
	std::string id;
	std::vector<std::string> texturePaths;
};