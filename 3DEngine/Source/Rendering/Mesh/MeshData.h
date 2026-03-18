#pragma once
#include <vector>
#include <Rendering\Data\VertexData.h>

struct MeshData
{
public :
	MeshData(const std::vector<VertexData>* nVertices, const std::vector<unsigned int>* nIndices, int nMaterialId);

	std::vector<VertexData> vertices;
	std::vector<unsigned int> indices;
	int materialId;
};