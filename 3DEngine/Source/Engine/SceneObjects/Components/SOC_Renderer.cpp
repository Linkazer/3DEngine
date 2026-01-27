#include "SOC_Renderer.h"

#include <iostream>

#include "Rendering\RenderingManager.h"

SOC_Renderer::SOC_Renderer()
{
}

SOC_Renderer::~SOC_Renderer()
{
} 

std::unique_ptr<SceneObjectComponent> SOC_Renderer::CloneAsUniquePtr(void) const
{
	return std::make_unique <SOC_Renderer>(*this);
}

void SOC_Renderer::Initialize()
{
	RenderingManager::GetInstance()->AddRendererToRender(this);
}

void SOC_Renderer::Destroy()
{
	RenderingManager::GetInstance()->RemoveRendererToRender(this);
}

void SOC_Renderer::GetRenderData()
{
	std::cout << "Render Object" << std::endl;
}
