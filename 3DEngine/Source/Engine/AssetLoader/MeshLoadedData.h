#pragma once
#include <vector>
#include <Rendering\Data\VertexData.h>

struct MeshLoadedData
{
public :
	std::vector<VertexData> vertices;
	std::vector<unsigned int> indices;
	int materialId;
};