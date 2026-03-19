#pragma once
#include <string>
#include <vector>

#include <Engine\AssetManagement\AssetLoader\Common\Data\TextureLoadedData.h>

struct MaterialLoadedData
{
	std::string id;
	std::string albedoTexturePath;
	std::string specularMapPath;
	std::string normalMapPath;
	float shininess;
};