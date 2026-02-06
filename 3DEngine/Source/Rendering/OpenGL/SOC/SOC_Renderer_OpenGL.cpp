#include "SOC_Renderer_OpenGL.h"

#include <memory>

#include "Rendering\OpenGL\Model\RenderModel_OpenGL.h"

SOC_Renderer_OpenGL::SOC_Renderer_OpenGL()
{
}

SOC_Renderer_OpenGL::~SOC_Renderer_OpenGL()
{
}

std::unique_ptr<SceneObjectComponent> SOC_Renderer_OpenGL::CloneAsUniquePtr() const
{
	std::unique_ptr<SOC_Renderer_OpenGL> result = std::make_unique <SOC_Renderer_OpenGL>();
	*result = *this;
	return result;
}

void SOC_Renderer_OpenGL::Initialize()
{
	SOC_Renderer::Initialize();
	SetModel();
}

void SOC_Renderer_OpenGL::Destroy()
{
	SOC_Renderer::Destroy();
}

void SOC_Renderer_OpenGL::SetModel()
{
	//CODE REVIEW : Pour les tests
	apiRenderModel = std::make_shared<RenderModel_OpenGL>();

	apiRenderModel->LoadFromFile();
	apiRenderModel->Initialize();

	renderModel = apiRenderModel;
}

unsigned int SOC_Renderer_OpenGL::GetRenderBuffer()
{
	return apiRenderModel->GetRenderBuffer();
}
