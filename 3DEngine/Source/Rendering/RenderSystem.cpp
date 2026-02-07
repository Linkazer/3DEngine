#include "RenderSystem.h"

#include <memory>

#include "Rendering\RenderAPI.h"
#include "Rendering\API\RenderAPI_OpenGL.h"
#include "Engine\SceneObjects\Components\SOC_Renderer.h"

RenderSystem::RenderSystem()
{
}

RenderSystem::~RenderSystem()
{
}

bool RenderSystem::Initialize()
{
	//CODE REVIEW : Mettre le choix de l'API, sauvegardé dans un fichier ou quoi
	renderAPI = std::make_unique<RenderAPI_OpenGL>();

	return renderAPI->Initialize();
}

void RenderSystem::Clean()
{
	if (renderAPI != nullptr)
	{
		renderAPI->Clean();
	}
}

void RenderSystem::Render(GLFWwindow& window, SceneViewport& viewportToRender)
{
	renderAPI->Render(window, viewportToRender);
}

std::shared_ptr<SOC_Renderer> RenderSystem::CreateRenderer()
{
	return renderAPI->CreateRenderer();
}

std::shared_ptr<MeshModel> RenderSystem::CreateMeshModel()
{
	return renderAPI->CreateMeshModel();
}

void RenderSystem::AddRendererToRender(const SOC_Renderer& rendererToAdd)
{
	renderAPI->AddRendererToRender(rendererToAdd);
}

void RenderSystem::RemoveRendererToRender(const SOC_Renderer& rendererToRemove)
{
}
