#include "SOC_Renderer.h"

#include "Rendering\RenderSystem.h"

SOC_Renderer::SOC_Renderer(SceneObject& nParentObject)
	: SceneObjectComponent(nParentObject)
{
}

void SOC_Renderer::Initialize()
{
	GetRenderSystem().AddRendererToRender(*this);
}

void SOC_Renderer::OnDestroy()
{
	GetRenderSystem().RemoveRendererToRender(*this);
}
