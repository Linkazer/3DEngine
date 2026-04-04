#include "MeshRenderer.h"

#include <Rendering\Common\RenderSystem.h>

MeshRenderer::MeshRenderer(Transform& nTransform)
	: transform(nTransform)
{
}

void MeshRenderer::AddToRenderLoop()
{
	RenderSystem::GetInstance().GetAPI().AddRendererToRender(*this);
}

void MeshRenderer::RemoveFromRenderLoop()
{
	RenderSystem::GetInstance().GetAPI().RemoveRendererToRender(*this);
}
