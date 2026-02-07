#ifndef OPENGL_SOC_RENDERER_H
#define OPENGL_SOC_RENDERER_H

#include "Engine\SceneObjects\Components\SOC_Renderer.h"

#include <vector>

#pragma once
class OpenGL_MeshModel;
class VertexData;

class OpenGL_SOC_Renderer : public SOC_Renderer
{
public :
	OpenGL_SOC_Renderer();
	virtual ~OpenGL_SOC_Renderer();

	std::unique_ptr <SceneObjectComponent> CloneAsUniquePtr() const override;

	void Initialize() override;
	void Destroy() override;

	void SetModel(MeshModel& meshToSet) override;

	int GetVAO() const;
	std::vector<unsigned int> GetIndices() const;

private :
	OpenGL_MeshModel* mesh;
};

#endif // !OPENGL_SOC_RENDERER_H
