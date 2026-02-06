#include "SOC_Renderer.h"

#include <iostream>

#include "Rendering\RenderingManager.h"
#include "Rendering\Model\RenderModel.h"

SOC_Renderer::SOC_Renderer()
{
}

SOC_Renderer::~SOC_Renderer()
{
} 

std::unique_ptr<SceneObjectComponent> SOC_Renderer::CloneAsUniquePtr(void) const
{
	std::unique_ptr<SOC_Renderer> result = std::make_unique <SOC_Renderer>();
	*result = *this;
	return result;
}

void SOC_Renderer::Initialize()
{
	RenderingManager::GetInstance()->AddRendererToRender(this);
}

void SOC_Renderer::Destroy()
{
	RenderingManager::GetInstance()->RemoveRendererToRender(this);
}

void SOC_Renderer::SetModel()
{

}

unsigned int SOC_Renderer::GetRenderBuffer()
{
	return renderModel->GetRenderBuffer();
}

std::vector<unsigned int> SOC_Renderer::GetIndices()
{
	return renderModel->GetIndices();
}
