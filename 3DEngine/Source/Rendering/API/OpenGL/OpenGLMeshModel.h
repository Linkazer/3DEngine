#pragma once
#include "Rendering\Mesh\MeshModel.h"

/// <summary>
/// MeshModel used by the OpenGLRenderProvider.
/// </summary>
class OpenGLMeshModel : public MeshModel
{
public:
	OpenGLMeshModel();
	~OpenGLMeshModel() override = default;

	void LoadMesh() override;

	unsigned int GetVAO() const;

private:
	unsigned int VBO;
	unsigned int EBO;
	unsigned int VAO;
};
