#include "OpenGLMeshData.h"

OpenGLMeshData::OpenGLMeshData(const std::vector<VertexData>* nVertices, const std::vector<unsigned int>* nIndices, int nMaterialId)
	: MeshData(nVertices, nIndices, nMaterialId)
{
}
