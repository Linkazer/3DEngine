#pragma once

#include <vector>

#include "Rendering\Mesh\MeshRenderer.h"
#include "Rendering\API\OpenGL\OpenGLMeshModel.h"

/// <summary>
/// MeshRenderer used by the OpenGLRenderProvider.
/// </summary>
class OpenGLMeshRenderer : public MeshRenderer
{
public :
	OpenGLMeshRenderer(Transform& nTransform);
	~OpenGLMeshRenderer() override = default;

	void SetModel(MeshModel* meshToSet) override;

	std::vector<OpenGLMeshData> GetMeshes() const;

private :
	OpenGLMeshModel* mesh;
};

