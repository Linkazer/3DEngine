#include "MeshRenderer.h"

#include <Rendering\Common\RenderSystem.h>

MeshRenderer::MeshRenderer(Transform& nTransform)
	: transform(nTransform)
{
}

void MeshRenderer::AddToRenderLoop()
{
	GetRenderSystem().GetAPI().AddRendererToRender(*this);
}

void MeshRenderer::RemoveFromRenderLoop()
{
	GetRenderSystem().GetAPI().RemoveRendererToRender(*this);
}
