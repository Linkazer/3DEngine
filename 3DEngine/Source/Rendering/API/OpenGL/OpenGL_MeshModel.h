#pragma once
#include "Rendering\Mesh\MeshModel.h"

class OpenGL_MeshModel : public MeshModel
{
public:
	OpenGL_MeshModel();
	~OpenGL_MeshModel() override = default;

	void LoadMesh() override;

	unsigned int GetVAO() const;

private:
	unsigned int VBO;
	unsigned int EBO;
	unsigned int VAO;
};
