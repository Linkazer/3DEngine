#pragma once
#include <vector>

#include "Engine\SceneObjects\Components\SOC_Renderer.h"
#include "Rendering\Mesh\MeshModel.h"

class OpenGL_MeshModel;
class VertexData;

class OpenGL_SOC_Renderer : public SOC_Renderer
{
public:
	OpenGL_SOC_Renderer(SceneObject& nParentObject);
	~OpenGL_SOC_Renderer() override = default;

	void Initialize() override;
	void OnDestroy() override;

	void SetModel(MeshModel& meshToSet) override;

	int GetVAO() const;
	std::vector<unsigned int> GetIndices() const;

private:
	OpenGL_MeshModel* mesh = nullptr;
};