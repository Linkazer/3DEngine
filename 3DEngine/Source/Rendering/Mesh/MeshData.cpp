#include "MeshData.h"

MeshData::MeshData(const std::vector<VertexData>* nVertices, const std::vector<unsigned int>* nIndices, int nMaterialId)
	: vertices(*nVertices)
	, indices(*nIndices)
	, materialId(nMaterialId)
{
}
