#include "MeshData.h"

MeshData::MeshData(const std::vector<VertexData>* nVertices, const std::vector<unsigned int>* nIndices)
	: vertices(*nVertices)
	, indices(*nIndices)
{
}
