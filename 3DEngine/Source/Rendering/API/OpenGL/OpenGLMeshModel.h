#pragma once
#include "Rendering\Mesh\MeshModel.h"
#include <Rendering\API\OpenGL\Mesh\OpenGLMeshData.h>

/// <summary>
/// MeshModel used by the OpenGLRenderProvider.
/// </summary>
class OpenGLMeshModel : public MeshModel
{
public:
	OpenGLMeshModel();
	~OpenGLMeshModel() override = default;

	void LoadMesh(const std::vector<MeshData>& meshesData) override;

	const std::vector<OpenGLMeshData> GetMeshes() const;

private:
	std::vector<OpenGLMeshData> meshes;

	OpenGLMeshData ProcessMesh(const MeshData& meshData) const;
};
