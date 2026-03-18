#pragma once
#include <vector>

#include <Rendering\Mesh\MeshData.h>

struct OpenGLMeshData : public MeshData
{
public:
	OpenGLMeshData(const std::vector<VertexData>* nVertices, const std::vector<unsigned int>* nIndices, int nMaterialId);

	unsigned int VAO = 0;
	unsigned int VBO = 0;
	unsigned int EBO = 0;
};