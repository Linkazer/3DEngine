#include "SOC_Renderer.h"

#include "Rendering\RenderSystem.h"

SOC_Renderer::SOC_Renderer(SceneObject& nParentObject, std::unique_ptr<MeshRenderer> nMeshRenderer)
	: SceneObjectComponent(nParentObject)
	, meshRenderer(std::move(nMeshRenderer))
{
}

void SOC_Renderer::Initialize()
{
	meshRenderer->AddToRenderLoop();
}

void SOC_Renderer::OnDestroy()
{
	meshRenderer->RemoveFromRenderLoop();
}

void SOC_Renderer::SetModel(MeshModel* meshToSet)
{
	meshRenderer->SetModel(meshToSet);
}
