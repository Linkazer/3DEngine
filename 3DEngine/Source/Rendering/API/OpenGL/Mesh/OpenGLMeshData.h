#pragma once
#include <vector>

#include <Rendering\Mesh\MeshData.h>
#include <Engine\AssetLoader\MeshLoadedData.h>

struct OpenGLMeshData : public MeshData
{
public:
	OpenGLMeshData(const std::vector<VertexData>& nVertices, const std::vector<unsigned int>& nIndices, int nMaterialId);
	~OpenGLMeshData() override = default;

	unsigned int VAO = 0;
	unsigned int VBO = 0;
	unsigned int EBO = 0;
};