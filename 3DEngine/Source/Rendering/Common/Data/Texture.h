#pragma once
#include <string>

#include <Engine\AssetManagement\AssetLoader\Common\Data\TextureLoadedData.h>

struct Texture
{
public :
	std::string type; // CODE REVIEW : On pourrait utiliser un Enum avec les différents types de textures qu'on prend en compte
	std::string path;
	int width;
	int height;
	int nrComponents;

	virtual void LoadTexture(const TextureLoadedData& loadedData) = 0;
};
