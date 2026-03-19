#pragma once
#include <vector>

#include <Rendering\Common\Data\VertexData.h>

struct MeshData
{
public :
	MeshData(const std::vector<VertexData>& nVertices, const std::vector<unsigned int>& nIndices, int nMaterialId);
	virtual ~MeshData() = default;

	const std::vector<VertexData> vertices;
	const std::vector<unsigned int> indices;
	int materialId;
};