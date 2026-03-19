#pragma once
#include <vector>

#include <Rendering\Common\Data\MeshData.h>
#include <Engine\AssetManagement\AssetLoader\Common\Data\MeshLoadedData.h>

struct OpenGLMeshData : public MeshData
{
public:
	OpenGLMeshData(const std::vector<VertexData>& nVertices, const std::vector<unsigned int>& nIndices, int nMaterialId);
	~OpenGLMeshData() override = default;

	unsigned int VAO = 0;
	unsigned int VBO = 0;
	unsigned int EBO = 0;
};