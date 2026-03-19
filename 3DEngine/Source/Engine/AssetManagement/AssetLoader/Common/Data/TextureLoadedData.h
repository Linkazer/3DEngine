#pragma once
#include <string>
#include <vector>

struct TextureLoadedData
{
	std::string path;
	std::vector<unsigned char> data;

	int width;
	int height;
	int nrComponents;
};
