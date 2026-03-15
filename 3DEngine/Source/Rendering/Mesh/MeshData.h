#pragma once
#include <vector>
#include <Rendering\Data\VertexData.h>

struct MeshData
{
public :
	MeshData(const std::vector<VertexData>* nVertices, const std::vector<unsigned int>* nIndices);

	std::vector<VertexData> vertices;
	std::vector<unsigned int> indices;
};