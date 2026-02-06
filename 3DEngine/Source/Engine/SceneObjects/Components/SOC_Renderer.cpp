#include "SOC_Renderer.h"

#include "Rendering\RenderSystem.h"

SOC_Renderer::SOC_Renderer()
{
}

SOC_Renderer::~SOC_Renderer()
{
}

void SOC_Renderer::Initialize()
{
	RenderSystem::GetInstance()->AddRendererToRender(*this);
}

void SOC_Renderer::Destroy()
{
	RenderSystem::GetInstance()->RemoveRendererToRender(*this);
}
