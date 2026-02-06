#ifndef RENDERMODEL_OPENGL
#define RENDERMODEL_OPENGL

#include "Rendering\Model\RenderModel.h"

#pragma once
class RenderModel_OpenGL : public RenderModel
{
public :
	RenderModel_OpenGL();
	virtual ~RenderModel_OpenGL();

	void Initialize() override;

	int GetRenderBuffer() override;

private :
	unsigned int VBO;
	unsigned int EBO;
	unsigned int VAO;
};

#endif // !RENDERMODEL_OPENGL
