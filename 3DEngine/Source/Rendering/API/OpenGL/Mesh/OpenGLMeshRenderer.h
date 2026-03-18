#pragma once

#include <vector>

#include "Rendering\Mesh\MeshRenderer.h"
#include "Rendering\API\OpenGL\OpenGLMeshModel.h"
#include <Rendering\Data\OpenGLMaterial.h>

/// <summary>
/// MeshRenderer used by the OpenGLRenderProvider.
/// </summary>
class OpenGLMeshRenderer : public MeshRenderer
{
public :
	OpenGLMeshRenderer(Transform& nTransform);
	~OpenGLMeshRenderer() override = default;

	void SetModel(std::string meshPath) override;
	void SetMaterial(std::string id) override;

	std::vector<OpenGLMeshData> GetMeshes() const;
	const std::vector<OpenGLMaterial*> GetMaterials() const;

private :
	OpenGLMeshModel* mesh;
};

