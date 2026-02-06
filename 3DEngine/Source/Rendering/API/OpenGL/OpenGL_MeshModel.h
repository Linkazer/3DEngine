#ifndef OPENGL_MESHMODEL_H
#define OPENGL_MESHMODEL_H

#include "Rendering\Mesh\MeshModel.h"

#pragma once
class OpenGL_MeshModel : public MeshModel
{
public :
	OpenGL_MeshModel();
	~OpenGL_MeshModel();

	void LoadMesh() override;

	unsigned int GetVAO() const;

private :
	unsigned int VBO;
	unsigned int EBO;
	unsigned int VAO;
};

#endif // !OPENGL_MESHMODEL_H
