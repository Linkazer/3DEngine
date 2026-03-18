#pragma once
#include "Rendering\Mesh\MeshModel.h"
#include <Rendering\API\OpenGL\Mesh\OpenGLMeshData.h>
#include <Rendering\Data\OpenGLMaterial.h>
#include <Engine\AssetLoader\MeshModelLoadedData.h>
#include <Engine\AssetLoader\MeshLoadedData.h>

/// <summary>
/// MeshModel used by the OpenGLRenderProvider.
/// </summary>
class OpenGLMeshModel : public MeshModel
{
public:
	OpenGLMeshModel();
	~OpenGLMeshModel() override = default;

	void LoadMesh(const MeshModelLoadedData& meshesData) override;

	const std::vector<OpenGLMeshData> GetMeshes() const;
	const std::vector<OpenGLMaterial*> GetMaterials() const;

private:
	std::vector<OpenGLMeshData> meshes;
	std::vector<OpenGLMaterial*> materials;

	OpenGLMeshData ProcessMesh(const MeshLoadedData& meshData) const;
};
